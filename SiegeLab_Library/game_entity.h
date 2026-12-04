#ifndef SIEGELAB_LIBRARY_GAME_ENTITY_H_
#define SIEGELAB_LIBRARY_GAME_ENTITY_H_

#include <limits>

#include <cyclone/body.h>

#include "entity_id.h"
#include "physics_world.h"

class GameEntity
{
 public:
  virtual ~GameEntity() = default;

  virtual void  Draw() = 0;
  virtual void  RegisterPhysics(PhysicsWorld& _world) {}
  virtual void  UnregisterColliders() {}
  virtual void  Update(float _delta_time) {}
  virtual bool  IsExpired() const { return false; }
  // Vitesse d'approche qui détruit l'entité ; infinie = indestructible.
  virtual float GetBreakThreshold() const
  {
    return std::numeric_limits<float>::infinity();
  }

  EntityId GetId() const { return m_id; }
  void     SetId(EntityId _id) { m_id = _id; }

 protected:
  cyclone::RigidBody m_body;

 private:
  EntityId m_id{-1, 0};
};

#endif  
