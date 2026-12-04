#pragma once

#include <concepts>
#include <cstddef>
#include <type_traits>
#include <utility>
#include <vector>

#include "entity_id.h"
#include "game_entity.h"
#include "object_pool.h"

// EntityType doit dériver de GameEntity, être concrète et constructible
// avec ArgTypes.
template <typename EntityType, typename... ArgTypes>
concept ConcreteEntity = std::derived_from<EntityType, GameEntity> &&
                         !std::is_abstract_v<EntityType> &&
                         std::constructible_from<EntityType, ArgTypes...>;

class SceneObjects
{
 public:
  static constexpr std::size_t kCapacity = 256;

  SceneObjects() = default;
  ~SceneObjects();

  // La scène possède ses entités : pas de copie.
  SceneObjects(const SceneObjects&) = delete;
  SceneObjects& operator=(const SceneObjects&) = delete;

  // Retourne {-1, 0} si la scène est pleine.
  template <typename EntityType, typename... ArgTypes>
    requires ConcreteEntity<EntityType, ArgTypes...>
  EntityId CreateEntity(ArgTypes&&... _args);

  GameEntity* Get(EntityId _id);   // nullptr si l'id est périmé ou invalide
  void        UpdateAll(float _delta_time);
  void        MarkForRemoval(EntityId _id);   // suppression différée
  void        FlushRemovals();                // désenregistre puis détruit
  void        Clear();
  void        DrawAll();
  std::size_t GetAliveCount() const { return m_alive_ids.size(); }

 private:
  using Pool = ObjectPool<GameEntity*, kCapacity>;

  void RemoveNow(EntityId _id);

  Pool                  m_pool;
  std::vector<EntityId> m_alive_ids;
  std::vector<EntityId> m_pending_removals;
};

template <typename EntityType, typename... ArgTypes>
  requires ConcreteEntity<EntityType, ArgTypes...>
EntityId SceneObjects::CreateEntity(ArgTypes&&... _args)
{
  if (m_alive_ids.size() >= kCapacity)
  {
    return {-1, 0};
  }
  const EntityId id = m_pool.Create();
  EntityType* entity = new EntityType(std::forward<ArgTypes>(_args)...);
  entity->SetId(id);
  *m_pool.Get(id) = entity;
  m_alive_ids.push_back(id);
  return id;
}

