#pragma once
#include "projectile.h"

class HeavyProjectile : public Projectile
{
 public:
  static constexpr float kMass = 2.f;     // kg
  static constexpr float kRadius = 0.36f; // m

 protected:
  void ConfigurePhysics() override { InitPhysics(kMass, kRadius); }
};

