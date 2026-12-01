#pragma once
#include "GameEntity.h"
#include "ShotSettings.h"
#include "cyclone/collide_fine.h"

class Projectile : public GameEntity {
public:
    void fire(const ShotSettings& shot);
    void draw() override;
    void registerPhysics(PhysicsWorld& world) override;
    void unregisterColliders() override;

protected:
    virtual void configurePhysics() = 0;                  // appelle initPhysics(masse, rayon)
    void initPhysics(float mass, float radius);

private:
    cyclone::CollisionSphere m_sphere;
    PhysicsWorld*            m_world = nullptr;
};