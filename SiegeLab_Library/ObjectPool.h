#pragma once
#include <array>
#include <cstddef>
#include <vector>

#include "EntityID.h"

template <typename T, std::size_t Capacity>

class ObjectPool{
    struct Slot
    {
        T* data;
        int generation = 0;
    };

    std::array<Slot, Capacity>  m_slots{};
    std::vector<int>            m_freeNextIndexes{};
    int                         m_nextFreeIndex = 0;
    
    void resetFreeList();
    
public:
    ObjectPool();
    ~ObjectPool();
    
    EntityId create();
    T*   get(EntityId id);
    bool destroy(EntityId id);
    void clear();
};

template <typename T, std::size_t Capacity>
void ObjectPool<T, Capacity>::resetFreeList()
{
}


template <typename T, std::size_t Capacity>
ObjectPool<T, Capacity>::ObjectPool()
{
    m_freeNextIndexes.reserve(Capacity);
    clear();
}

template <typename T, std::size_t Capacity>
ObjectPool<T, Capacity>::~ObjectPool()
{
   clear();
}

template <typename T, std::size_t Capacity>
EntityId ObjectPool<T, Capacity>::create()
{
    if (m_freeNextIndexes.empty())
        return {-1, 0};                       

    int index = m_freeNextIndexes.back();
    m_freeNextIndexes.pop_back();

    m_slots[index].data = new T();
    return {index, m_slots[index].generation};
}

template <typename T, std::size_t Capacity>
T* ObjectPool<T, Capacity>::get(EntityId id)
{
    if (id.slot < 0 || id.slot >= static_cast<int>(Capacity))
        return nullptr;
    
    Slot &slot = m_slots[id.slot];
    if (slot.generation != id.generation)
        return nullptr;
    
    return slot.data;
}

template <typename T, std::size_t Capacity>
bool ObjectPool<T, Capacity>::destroy(EntityId id)
{
    if (get(id) == nullptr)
        return false;
    
    Slot& slot = m_slots[id.slot];
    
    delete slot.data;
    slot.data = nullptr;
    slot.generation += 1;
    m_freeNextIndexes.push_back(id.slot);
    return true;
    
}

template <typename T, std::size_t Capacity>
void ObjectPool<T, Capacity>::clear()
{
    for (int i = 0; i < Capacity; i++)
    {
        if (m_slots[i].data != nullptr)
        {
            delete m_slots[i].data;
            m_slots[i].data = nullptr;
            m_slots[i].generation += 1;
        }
    }
    m_freeNextIndexes.clear();
    for (std::size_t i = 0; i < Capacity; i++)
        m_freeNextIndexes.push_back(static_cast<int>(Capacity - 1 - i));
}
