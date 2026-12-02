#pragma once
#include "EntityID.h"
#include "cyclone/body.h"
#include "cyclone/collide_fine.h"

// Non propriétaire : les pointeurs visent des objets possédés par les entités.
struct PhysicsRegistration
{
    EntityId                  id{ -1, 0 };
    cyclone::RigidBody* bodyPtr = nullptr;
    cyclone::CollisionSphere* spherePtr = nullptr;   // exactement un des deux est non nul
    cyclone::CollisionBox* boxPtr = nullptr;
};