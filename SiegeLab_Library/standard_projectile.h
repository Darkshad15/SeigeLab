#pragma once
#include "projectile.h"

class StandardProjectile : public Projectile
{
 public:
  static constexpr float kMass = 1.f;     // kg
  static constexpr float kRadius = 0.28f; // m

 protected:
  void ConfigurePhysics() override { InitPhysics(kMass, kRadius); }
};

