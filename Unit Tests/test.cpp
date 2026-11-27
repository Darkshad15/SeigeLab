// Tests P01-P05 de la spécification (suite "Pool").
#include "pch.h"          // doit rester en premier (précompiled header du projet)


namespace
{
    // create() de votre pool n'a pas d'arguments : on crée, puis on écrit la valeur.
    // (T = int, donc new int() donne 0 avant l'écriture.)
    template <std::size_t N>
    EntityId createWith(ObjectPool<int, N>& pool, int value)
    {
        EntityId id = pool.create();
        if (int* p = pool.get(id))
            *p = value;
        return id;
    }

    bool sameId(EntityId a, EntityId b) { return a.slot == b.slot && a.generation == b.generation; }
}

// P01 · Pool.CapacityLimit
TEST(Pool, CapacityLimit)
{
    ObjectPool<int, 3> pool;

    const EntityId a = createWith(pool, 10);
    const EntityId b = createWith(pool, 20);
    const EntityId c = createWith(pool, 30);
    const EntityId d = createWith(pool, 40);   // pool plein : doit échouer

    int* test = pool.get(a);
    // trois ids valides pour 10/20/30
    ASSERT_NE(pool.get(a), nullptr);
    ASSERT_NE(pool.get(b), nullptr);
    ASSERT_NE(pool.get(c), nullptr);
    EXPECT_EQ(*pool.get(a), 10);
    EXPECT_EQ(*pool.get(b), 20);
    EXPECT_EQ(*pool.get(c), 30);

    // la création de 40 échoue
    EXPECT_EQ(d.slot, -1);
    EXPECT_EQ(pool.get(d), nullptr);

    // valeurs d'origine inchangées par la tentative ratée (relues après)
    EXPECT_EQ(*pool.get(a), 10);
    EXPECT_EQ(*pool.get(b), 20);
    EXPECT_EQ(*pool.get(c), 30);

    // 3 objets vivants
    int live = 0;
    for (EntityId id : {a, b, c, d})
        if (pool.get(id) != nullptr) ++live;
    EXPECT_EQ(live, 3);
}

// P02 · Pool.RecycledSlotChangesGeneration
TEST(Pool, RecycledSlotChangesGeneration)
{
    ObjectPool<int, 1> pool;

    const EntityId a = createWith(pool, 7);
    ASSERT_EQ(a.slot, 0);
    const int g = a.generation;

    ASSERT_TRUE(pool.destroy(a));
    const EntityId b = createWith(pool, 42);

    EXPECT_EQ(b.slot, 0);                // même slot
    EXPECT_NE(b.generation, g);          // génération différente
    EXPECT_EQ(b.generation, g + 1);      // ici : g + 1
    EXPECT_FALSE(sameId(a, b));          // ids différents
}

// P03 · Pool.StaleHandleRejected
TEST(Pool, StaleHandleRejected)
{
    ObjectPool<int, 1> pool;

    const EntityId idA = createWith(pool, 7);
    ASSERT_TRUE(pool.destroy(idA));
    const EntityId idB = createWith(pool, 42);

    EXPECT_EQ(pool.get(idA), nullptr);   // l'ancien handle ne renvoie rien

    int* b = pool.get(idB);
    ASSERT_NE(b, nullptr);
    EXPECT_EQ(*b, 42);
    EXPECT_NE(*b, 7);                    // jamais l'ancienne valeur
}

// P04 · Pool.LiveAddressStable
TEST(Pool, LiveAddressStable)
{
    ObjectPool<int, 3> pool;

    const EntityId a = createWith(pool, 10);
    int* const p = pool.get(a);
    ASSERT_NE(p, nullptr);

    (void)createWith(pool, 20);
    (void)createWith(pool, 30);

    int* const after = pool.get(a);
    EXPECT_EQ(after, p);                 // exactement la même adresse
    ASSERT_NE(after, nullptr);
    EXPECT_EQ(*after, 10);               // et la même valeur
}

// P05 · Pool.ClearInvalidatesHandles
TEST(Pool, ClearInvalidatesHandles)
{
    ObjectPool<int, 2> pool;

    const EntityId a = createWith(pool, 10);
    const EntityId b = createWith(pool, 20);
    ASSERT_NE(pool.get(a), nullptr);
    ASSERT_NE(pool.get(b), nullptr);

    pool.clear();

    // aucun ancien id n'est valide
    EXPECT_EQ(pool.get(a), nullptr);
    EXPECT_EQ(pool.get(b), nullptr);

    // C est créé avec succès et vaut 30
    const EntityId c = createWith(pool, 30);
    ASSERT_NE(c.slot, -1);
    ASSERT_NE(pool.get(c), nullptr);
    EXPECT_EQ(*pool.get(c), 30);

    // les anciens ids restent invalides même après la nouvelle création
    EXPECT_EQ(pool.get(a), nullptr);
    EXPECT_EQ(pool.get(b), nullptr);
    EXPECT_FALSE(sameId(c, a));
    EXPECT_FALSE(sameId(c, b));

    // le pool était vide après clear() : C seul est vivant, il reste donc de la place pour 1 de plus
    const EntityId d = createWith(pool, 40);
    EXPECT_NE(d.slot, -1);
    EXPECT_EQ(createWith(pool, 50).slot, -1);   // et pas plus que Capacity (2)
}