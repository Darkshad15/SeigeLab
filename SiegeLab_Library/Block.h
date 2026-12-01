#pragma once
#include "GameEntity.h"
#include "cyclone/collide_fine.h"
#include "raylib.h"

class Block : public GameEntity {
public:
    virtual void configurePhysics() = 0;
    void draw() override;
    void registerPhysics(PhysicsWorld& world) override;
    void unregisterColliders() override;

protected:
    void initBox(float mass, cyclone::Vector3 size, cyclone::Vector3 center);

    ::Color m_color = GRAY;

private:
    cyclone::CollisionBox m_box;
    PhysicsWorld*         m_world = nullptr;
};