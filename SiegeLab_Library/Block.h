#pragma once


#include <cyclone/body.h>
#include <cyclone/collide_fine.h>
#include <raylib.h>

#include "game_entity.h"
#include "physics_world.h"

class Block : public GameEntity
{
 public:
  virtual void ConfigurePhysics() = 0;
  void         Draw() override;
  void         RegisterPhysics(PhysicsWorld& _world) override;
  void         UnregisterColliders() override;

 protected:
  void InitBox(float _mass, const cyclone::Vector3& _size,
               const cyclone::Vector3& _center);

  ::Color m_color = GRAY;

 private:
  void SetFixedMass();
  void SetSolidBoxMass(float _mass, const cyclone::Vector3& _size);
  void ResetBodyState(const cyclone::Vector3& _center, float _gravity);

  cyclone::CollisionBox m_box;
  PhysicsWorld*         m_world = nullptr;
};

