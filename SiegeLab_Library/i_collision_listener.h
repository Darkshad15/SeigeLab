#pragma once


#include "entity_id.h"

struct CollisionEvent
{
  EntityId first;           // {-1, 0} si c'est le sol
  EntityId second;
  float    closing_speed;   // m/s, mesurée avant la résolution
};

class ICollisionListener
{
 public:
  virtual ~ICollisionListener() = default;
  virtual void OnCollision(const CollisionEvent& _event) = 0;
};
