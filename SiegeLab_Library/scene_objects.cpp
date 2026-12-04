#include "scene_objects.h"

#include <algorithm>

namespace
{

bool IsSameId(EntityId _first, EntityId _second)
{
  return _first.slot == _second.slot &&
         _first.generation == _second.generation;
}

}  // namespace

SceneObjects::~SceneObjects()
{
  Clear();
}

GameEntity* SceneObjects::Get(EntityId _id)
{
  GameEntity** entity = m_pool.Get(_id);
  if (entity == nullptr)
  {
    return nullptr;
  }
  return *entity;
}

void SceneObjects::UpdateAll(float _delta_time)
{
  for (EntityId id : m_alive_ids)
  {
    GameEntity* entity = Get(id);
    if (entity == nullptr)
    {
      continue;
    }
    entity->Update(_delta_time);
    if (entity->IsExpired())
    {
      MarkForRemoval(id);
    }
  }
  // Après la boucle : RemoveNow modifie m_alive_ids.
  FlushRemovals();
}

void SceneObjects::MarkForRemoval(EntityId _id)
{
  m_pending_removals.push_back(_id);
}

void SceneObjects::FlushRemovals()
{
  // Un id marqué deux fois ou périmé est ignoré par RemoveNow.
  for (EntityId id : m_pending_removals)
  {
    RemoveNow(id);
  }
  m_pending_removals.clear();
}

void SceneObjects::RemoveNow(EntityId _id)
{
  GameEntity* entity = Get(_id);
  if (entity == nullptr)
  {
    return;
  }
  entity->UnregisterColliders();   // d'abord désenregistrer,
  delete entity;                   // puis détruire.
  m_pool.Destroy(_id);

  std::erase_if(m_alive_ids, [_id](EntityId _other)
  {
    return IsSameId(_other, _id);
  });
}

void SceneObjects::Clear()
{
  for (EntityId id : m_alive_ids)
  {
    GameEntity* entity = Get(id);
    if (entity != nullptr)
    {
      entity->UnregisterColliders();   // avant toute destruction
      delete entity;
    }
  }
  m_pool.Clear();
  m_alive_ids.clear();
  m_pending_removals.clear();
}

void SceneObjects::DrawAll()
{
  for (EntityId id : m_alive_ids)
  {
    GameEntity* entity = Get(id);
    if (entity != nullptr)
    {
      entity->Draw();
    }
  }
}
