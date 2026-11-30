#pragma once
#include "raylib.h"

enum class ProjectileKind { Standard, Heavy };

// Ce que le lanceur transmet au tir : aucune dépendance à la caméra.
struct ShotSettings
{
    Vector3        origin{0.f, 0.f, 0.f};
    Vector3        direction{1.f, 0.f, 0.f};   // normalisée, repère monde
    float          speed = 0.f;                // m/s
    ProjectileKind projectileKind = ProjectileKind::Standard;

    // vitesse initiale = direction × speed
    Vector3 initialVelocity() const
    {
        return {direction.x * speed, direction.y * speed, direction.z * speed};
    }
};