#pragma once
#include "cyclone/body.h"
#include "EntityID.h"

class PhysicsWorld;

class GameEntity {
public:
    virtual ~GameEntity() = default;
    virtual void draw() = 0;
    virtual void registerPhysics(EntityId id, PhysicsWorld& world) {}

    virtual void update(float deltaTime) {}
    virtual bool isExpired() const { return false; }   // vrai = à supprimer

protected:
    cyclone::RigidBody m_body;
};