#include "pch.h"          // doit rester en premier
#include "SceneObjects.h"

namespace
{
    int g_registeredColliders = 0;   // simule le registre de colliders
    int g_constructed = 0;
    int g_destroyed   = 0;

    struct Player : GameEntity
    {
        int hp;
        bool registered = false;
        explicit Player(int h = 100) : hp(h) { ++g_constructed; registered = true; ++g_registeredColliders; }
        ~Player() override { ++g_destroyed; }
        void draw() override {}
        void unregisterColliders() override
        {
            if (registered) { registered = false; --g_registeredColliders; }
        }
    };
    struct Enemy : GameEntity { void draw() override {} };
    struct AbstractEntity : GameEntity {};          // draw() non implémentée
    struct Unrelated {};

    void resetCounters() { g_registeredColliders = g_constructed = g_destroyed = 0; }
}

// Concepts : cas positifs et négatifs
static_assert(ConcreteEntity<Player>);
static_assert(ConcreteEntity<Player, int>);
static_assert(ConcreteEntity<Enemy>);
static_assert(!ConcreteEntity<AbstractEntity>);
static_assert(!ConcreteEntity<Unrelated>);
static_assert(!ConcreteEntity<Player, int, int>);   // pas constructible avec ces arguments

TEST(SceneObjects, GO01_CreateEntityReturnsRightDerivedType)
{
    resetCounters();
    SceneObjects scene;
    EntityId id = scene.createEntity<Player>(75);

    GameEntity* e = scene.get(id);
    ASSERT_NE(e, nullptr);
    auto* p = dynamic_cast<Player*>(e);
    ASSERT_NE(p, nullptr);
    EXPECT_EQ(p->hp, 75);
    EXPECT_EQ(dynamic_cast<Enemy*>(e), nullptr);
}

TEST(SceneObjects, GO01_FullSceneReturnsInvalidId)
{
    SceneObjects scene;
    for (std::size_t i = 0; i < SceneObjects::Capacity; ++i)
        EXPECT_GE(scene.createEntity<Enemy>().slot, 0);
    EXPECT_EQ(scene.createEntity<Enemy>().slot, -1);
}

TEST(SceneObjects, GO05_FlushDestroysOnceAndInvalidatesId)
{
    resetCounters();
    SceneObjects scene;
    EntityId id = scene.createEntity<Player>();

    scene.markForRemoval(id);
    scene.markForRemoval(id);                  // marqué deux fois
    EXPECT_NE(scene.get(id), nullptr);         // rien n'est détruit avant flush
    scene.flushRemovals();

    EXPECT_EQ(scene.get(id), nullptr);
    EXPECT_EQ(g_destroyed, 1);                 // une seule destruction
    EXPECT_EQ(scene.aliveCount(), 0u);
}

TEST(SceneObjects, GO05_NoLeakAfterMixedUse)
{
    resetCounters();
    {
        SceneObjects scene;
        EntityId a = scene.createEntity<Player>();
        (void)scene.createEntity<Player>();
        scene.markForRemoval(a);
        scene.flushRemovals();
        (void)scene.createEntity<Player>();
        scene.clear();
        (void)scene.createEntity<Player>();
    }                                          // destructeur de la scène
    EXPECT_EQ(g_constructed, g_destroyed);
}

TEST(SceneObjects, GO06_ColliderUnregisteredOnEveryDestructionPath)
{
    resetCounters();
    {
        SceneObjects scene;
        EntityId a = scene.createEntity<Player>();
        (void)scene.createEntity<Player>();
        (void)scene.createEntity<Player>();
        EXPECT_EQ(g_registeredColliders, 3);

        scene.markForRemoval(a);               // chemin 1 : flushRemovals
        scene.flushRemovals();
        EXPECT_EQ(g_registeredColliders, 2);

        scene.clear();                         // chemin 2 : clear
        EXPECT_EQ(g_registeredColliders, 0);

        (void)scene.createEntity<Player>();
        EXPECT_EQ(g_registeredColliders, 1);
    }                                          // chemin 3 : destructeur
    EXPECT_EQ(g_registeredColliders, 0);
}

TEST(SceneObjects, StaleIdNeverResolvesToNewEntity)
{
    SceneObjects scene;
    EntityId old = scene.createEntity<Player>(1);
    scene.markForRemoval(old);
    scene.flushRemovals();

    EntityId fresh = scene.createEntity<Player>(2);
    EXPECT_EQ(fresh.slot, old.slot);           // même slot recyclé
    EXPECT_EQ(scene.get(old), nullptr);        // mais l'ancien id est rejeté
    ASSERT_NE(scene.get(fresh), nullptr);
    EXPECT_EQ(static_cast<Player*>(scene.get(fresh))->hp, 2);
}