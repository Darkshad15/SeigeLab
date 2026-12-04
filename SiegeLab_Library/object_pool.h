#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "entity_id.h"

// Stockage à capacité fixe : l'adresse d'un élément ne change jamais.
// Le pool ne possède pas ce que pointent ses valeurs : l'appelant libère
// la mémoire avant Destroy ou Clear.
template <typename ValueType, std::size_t kCapacity>
class ObjectPool
{
 public:
  ObjectPool();

  EntityId   Create();
  ValueType* Get(EntityId _id);
  bool       Destroy(EntityId _id);
  void       Clear();

 private:
  struct Slot
  {
    ValueType value{};
    int       generation = 0;
    bool      is_used = false;
  };

  std::array<Slot, kCapacity> m_slots{};
  std::vector<int>            m_free_slot_indexes;
};

template <typename ValueType, std::size_t kCapacity>
ObjectPool<ValueType, kCapacity>::ObjectPool()
{
  m_free_slot_indexes.reserve(kCapacity);
  Clear();
}

template <typename ValueType, std::size_t kCapacity>
EntityId ObjectPool<ValueType, kCapacity>::Create()
{
  if (m_free_slot_indexes.empty())
  {
    return {-1, 0};
  }
  const int index = m_free_slot_indexes.back();
  m_free_slot_indexes.pop_back();

  Slot& slot = m_slots[static_cast<std::size_t>(index)];
  slot.is_used = true;
  return {index, slot.generation};
}

template <typename ValueType, std::size_t kCapacity>
ValueType* ObjectPool<ValueType, kCapacity>::Get(EntityId _id)
{
  if (_id.slot < 0 || _id.slot >= static_cast<int>(kCapacity))
  {
    return nullptr;
  }
  Slot& slot = m_slots[static_cast<std::size_t>(_id.slot)];
  if (!slot.is_used || slot.generation != _id.generation)
  {
    return nullptr;
  }
  return &slot.value;
}

template <typename ValueType, std::size_t kCapacity>
bool ObjectPool<ValueType, kCapacity>::Destroy(EntityId _id)
{
  if (Get(_id) == nullptr)
  {
    return false;
  }
  Slot& slot = m_slots[static_cast<std::size_t>(_id.slot)];
  slot.value = ValueType{};
  slot.is_used = false;
  ++slot.generation;
  m_free_slot_indexes.push_back(_id.slot);
  return true;
}

template <typename ValueType, std::size_t kCapacity>
void ObjectPool<ValueType, kCapacity>::Clear()
{
  for (Slot& slot : m_slots)
  {
    if (slot.is_used)
    {
      slot.value = ValueType{};
      slot.is_used = false;
      ++slot.generation;
    }
  }
  m_free_slot_indexes.clear();
  for (std::size_t i = 0; i < kCapacity; ++i)
  {
    m_free_slot_indexes.push_back(static_cast<int>(kCapacity - 1 - i));
  }
}

