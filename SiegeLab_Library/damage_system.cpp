#include "damage_system.h"

#include "entity_id.h"
#include "game_entity.h"

void DamageSystem::OnCollision(const CollisionEvent& _event)
{
  for (const EntityId id : {_event.first, _event.second})
  {
    const GameEntity* entity = m_scene->Get(id);   // valide l'ID cible
    if (entity == nullptr)
    {
      continue;
    }
    // Plusieurs marques pour un même id : ignorées par la scène.
    if (_event.closing_speed >= entity->GetBreakThreshold())
    {
      m_scene->MarkForRemoval(id);
    }
  }
}
