#pragma once
#include "cyclone/body.h"

class PhysicsWorld;

class GameEntity {
public:
    virtual ~GameEntity() = default;
    virtual void draw() = 0;
    virtual void registerPhysics(PhysicsWorld& world) {}
    virtual void unregisterColliders() {}

protected:
    cyclone::RigidBody m_body;
};