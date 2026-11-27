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


template <typename T, typename... Args>
concept ConcreteEntity =
    std::derived_from<T, GameEntity> &&
    !std::is_abstract_v<T> &&
    std::constructible_from<T, Args...>;


class SceneObjects
{
public:
    static constexpr std::size_t Capacity = 256;
    
    SceneObjects() = default;
    ~SceneObjects() { clear();}
    
    SceneObjects(const SceneObjects&) = delete;
    SceneObjects& operator=(const SceneObjects&) = delete;

    template <typename T, typename... Args>
        requires ConcreteEntity<T, Args...>
    EntityId createEntity(Args&&... args)
    {
        EntityId id = m_pool.create();           
        if (id.slot < 0)
            return id;                          

        try
        {
            *m_pool.get(id) = std::make_unique<T>(std::forward<Args>(args)...);
        }
        catch (...)                             
        {
            m_pool.destroy(id);
            throw;
        }

        m_aliveIds.push_back(id);
        return id;
    }
    
    GameEntity* get(EntityId id)
    {
        std::unique_ptr<GameEntity>* entry = m_pool.get(id);
        return entry ? entry->get() : nullptr;
    }
    
    void markForRemoval(EntityId id) { m_pendingRemovals.push_back(id); }
    
    void flushRemovals()
    {
        for (EntityId id : m_pendingRemovals)
            removeNow(id);                       // un id marqué deux fois est ignoré (get() == nullptr)
        m_pendingRemovals.clear();
    }
    
    void drawAll()
    {
        for (EntityId id : m_aliveIds)
            if (GameEntity* entity = get(id))
                entity->draw();
    }
    
    void clear()
    {
        for (EntityId id : m_aliveIds)
            if (GameEntity* entity = get(id))
                entity->unregisterColliders();
        m_pool.clear();
        m_aliveIds.clear();
        m_pendingRemovals.clear();
    }

    std::size_t aliveCount() const { return m_aliveIds.size(); }
    
    
private:
    void removeNow(EntityId id)
    {
        GameEntity* entity = get(id);
        if (entity == nullptr)
            return;                              

        entity->unregisterColliders();           
        m_pool.destroy(id);                      

        std::erase_if(m_aliveIds, [id](EntityId other)
        {
            return other.slot == id.slot && other.generation == id.generation;
        });
    }

    ObjectPool<std::unique_ptr<GameEntity>, Capacity> m_pool;
    std::vector<EntityId> m_aliveIds;
    std::vector<EntityId> m_pendingRemovals;
};



