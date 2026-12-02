#pragma once
#include <concepts>
#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

#include "EntityID.h"
#include "GameEntity.h"
#include "ObjectPool.h"

class PhysicsWorld;                            // AJOUT 1

// T doit : dériver de GameEntity, être concrète, et être constructible avec Args.
template <typename T, typename... Args>
concept ConcreteEntity = std::derived_from<T, GameEntity>
&& !std::is_abstract_v<T>
&& std::constructible_from<T, Args...>;

class SceneObjects
{
public:
    static constexpr std::size_t Capacity = 256;

    SceneObjects() = default;
    ~SceneObjects();

    // La scène possède le pool : pas de copie.
    SceneObjects(const SceneObjects&) = delete;
    SceneObjects& operator=(const SceneObjects&) = delete;

    // Monde physique non propriétaire : la scène y désenregistre avant de détruire.
    void bindPhysics(PhysicsWorld* world) { m_world = world; }   // AJOUT 2

    // Crée une entité de type T. Retourne {-1, 0} si la scène est pleine.
    template <typename T, typename... Args>
        requires ConcreteEntity<T, Args...>
    EntityId createEntity(Args&&... args);

    GameEntity* get(EntityId id);              // nullptr si l'id est périmé ou invalide

    void updateAll(float deltaTime);

    void markForRemoval(EntityId id);          // suppression différée
    void flushRemovals();                      // désenregistre puis détruit
    void clear();

    void        drawAll();                     // parcourt les entités vivantes
    std::size_t aliveCount() const { return m_aliveIds.size(); }

private:
    using Pool = ObjectPool<std::unique_ptr<GameEntity>, Capacity>;

    void removeNow(EntityId id);

    PhysicsWorld* m_world = nullptr;   // AJOUT 3
    Pool                  m_pool;
    std::vector<EntityId> m_aliveIds;          // remplace forEach : ids des entités vivantes
    std::vector<EntityId> m_pendingRemovals;
};

template <typename T, typename... Args>
    requires ConcreteEntity<T, Args...>
EntityId SceneObjects::createEntity(Args&&... args)
{
    if (m_aliveIds.size() >= Capacity)
        return { -1, 0 };                        // scène pleine

    // On construit d'abord : si le constructeur lève, le pool n'a pas été touché.
    auto entity = std::make_unique<T>(std::forward<Args>(args)...);

    const EntityId id = m_pool.create();       // un slot libre existe (vérifié plus haut)
    *m_pool.get(id) = std::move(entity);
    m_aliveIds.push_back(id);
    return id;
}