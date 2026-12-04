#pragma once

#include <raylib.h>

enum class ProjectileKind
{
  kStandard,
  kHeavy,
};

// Ce que le lanceur transmet au tir : aucune dépendance à la caméra.
struct ShotSettings
{
  Vector3        origin{0.f, 0.f, 0.f};
  Vector3        direction{1.f, 0.f, 0.f};   // normalisée, repère monde
  float          speed = 0.f;                // m/s
  ProjectileKind projectile_kind = ProjectileKind::kStandard;

  // vitesse initiale = direction x speed
  Vector3 InitialVelocity() const
  {
    return {direction.x * speed, direction.y * speed, direction.z * speed};
  }
};


