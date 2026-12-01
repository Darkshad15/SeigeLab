#pragma once
#include "cyclone/body.h"
#include "cyclone/collide_fine.h"
#include "ShotSettings.h"

// Corps temporaire : jamais enregistré dans le monde ni dans la scène.
struct GhostBody
{
    explicit GhostBody(const ShotSettings& shot);

    // sphere pointe vers body : une copie pointerait vers l'ancien corps.
    GhostBody(const GhostBody&)            = delete;
    GhostBody& operator=(const GhostBody&) = delete;

    cyclone::RigidBody       body;
    cyclone::CollisionSphere sphere;
};