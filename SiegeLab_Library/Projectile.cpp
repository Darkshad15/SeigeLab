#include "Projectile.h"
#include "PhysicsWorld.h"
#include "raylib.h"

void Projectile::initPhysics(float mass, float radius)
{
    const float inertia = 0.4f * mass * radius * radius;   // sphère pleine : 2/5·m·r²
    cyclone::Matrix3 tensor;
    tensor.setDiagonal(inertia, inertia, inertia);

    m_body.setMass(mass);
    m_body.setInertiaTensor(tensor);
    m_body.setDamping(0.99f, 0.8f);
    m_body.setAcceleration(cyclone::Vector3(0, -9.81f, 0));
    m_body.setOrientation(cyclone::Quaternion(1, 0, 0, 0));

    m_sphere.body   = &m_body;
    m_sphere.radius = radius;
    
    m_body.setAwake(true);
    m_body.setCanSleep(false);     
    m_body.clearAccumulators();
}

void Projectile::fire(const ShotSettings& shot)
{
    configurePhysics();

    m_body.setPosition(shot.origin.x, shot.origin.y, shot.origin.z);
    const ::Vector3 velocity = shot.initialVelocity();
    m_body.setVelocity(velocity.x, velocity.y, velocity.z);
    m_body.calculateDerivedData();
}

void Projectile::draw()
{
    const cyclone::Vector3 position = m_body.getPosition();
    DrawSphere(::Vector3{ (float)position.x, (float)position.y, (float)position.z },
               (float)m_sphere.radius, BLACK);
}

void Projectile::registerPhysics(PhysicsWorld& world)
{
    m_world = &world;
    world.addBody(&m_body);
    world.addSphere(&m_sphere);
}

void Projectile::unregisterColliders()
{
    if (m_world == nullptr)
        return;
    m_world->removeSphere(&m_sphere);
    m_world->removeBody(&m_body);
    m_world = nullptr;
}