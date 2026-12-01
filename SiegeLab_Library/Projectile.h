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

    void update(float deltaTime) override {}
    bool isExpired() const override { return false; }   // vrai = à supprimer

protected:
    virtual void configurePhysics() = 0;                  // appelle initPhysics(masse, rayon)
    void initPhysics(float mass, float radius);

private:
    
    static constexpr float LifetimeSeconds = 5.f;
    float m_secondsAlive = 0.f;
    
    cyclone::CollisionSphere m_sphere;
    PhysicsWorld*            m_world = nullptr;
};