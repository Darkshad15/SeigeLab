#pragma once

#include <cyclone/collide_fine.h>

#include "game_entity.h"
#include "physics_world.h"
#include "shot_settings.h"

class Projectile : public GameEntity
{
 public:
  void Fire(const ShotSettings& _shot);
  void Draw() override;
  void RegisterPhysics(PhysicsWorld& _world) override;
  void UnregisterColliders() override;

  void Update(float _delta_time) override { m_seconds_alive += _delta_time; }
  bool IsExpired() const override
  {
    return m_seconds_alive >= kLifetimeSeconds;
  }

 protected:
  virtual void ConfigurePhysics() = 0;   // appelle InitPhysics(masse, rayon)
  void         InitPhysics(float _mass, float _radius);

 private:
  static constexpr float kLifetimeSeconds = 5.f;

  float                    m_seconds_alive = 0.f;
  cyclone::CollisionSphere m_sphere;
  PhysicsWorld*            m_world = nullptr;
};


