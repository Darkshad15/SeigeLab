#include "SceneObjects.h"
#include "PhysicsWorld.h"
#include <algorithm>

namespace
{
    bool sameId(EntityId a, EntityId b) { return a.slot == b.slot && a.generation == b.generation; }
}

SceneObjects::~SceneObjects()
{
    clear();
}

GameEntity* SceneObjects::get(EntityId id)
{
    auto* entity = m_pool.get(id);
    return entity ? entity->get() : nullptr;
}

void SceneObjects::updateAll(float deltaTime)
{
    for (EntityId id : m_aliveIds)
    {
        GameEntity* entity = get(id);
        if (entity == nullptr)
            continue;

        entity->update(deltaTime);
        if (entity->isExpired())
            markForRemoval(id);
    }
    flushRemovals();    // après la boucle : removeNow modifie m_aliveIds
}

void SceneObjects::markForRemoval(EntityId id)
{
    m_pendingRemovals.push_back(id);
}

void SceneObjects::flushRemovals()
{
    for (EntityId id : m_pendingRemovals)
        removeNow(id);                         // id marqué deux fois ou périmé : ignoré
    m_pendingRemovals.clear();
}

void SceneObjects::removeNow(EntityId id)
{
    if (get(id) == nullptr)
        return;

    if (m_world != nullptr)
        m_world->unregisterObject(id);             // 1) désenregistrer
    m_pool.destroy(id);                            // 2) puis détruire

    std::erase_if(m_aliveIds, [id](EntityId other) { return sameId(other, id); });
}

void SceneObjects::clear()
{
    if (m_world != nullptr)
        for (EntityId id : m_aliveIds)
            m_world->unregisterObject(id);         // avant toute destruction

    m_pool.clear();
    m_aliveIds.clear();
    m_pendingRemovals.clear();
}

void SceneObjects::drawAll()
{
    for (EntityId id : m_aliveIds)
        if (GameEntity* entity = get(id))
            entity->draw();
}
