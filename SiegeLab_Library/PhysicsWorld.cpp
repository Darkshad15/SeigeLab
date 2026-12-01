#include "PhysicsWorld.h"
#include <algorithm>

PhysicsWorld::PhysicsWorld()
{
    m_ground.direction = cyclone::Vector3(0, 1, 0);   // vecteur explicite (X/Y échangés dans la lib)
    m_ground.offset    = 0;
    m_contacts.contactArray = m_contactStorage.data();
}

void PhysicsWorld::removeBody(cyclone::RigidBody* body)
{
    std::erase(m_bodies, body);
}

void PhysicsWorld::removeSphere(cyclone::CollisionSphere* sphere)
{
    std::erase(m_spheres, sphere);
}

void PhysicsWorld::step(float deltaTime)
{
    for (cyclone::RigidBody* body : m_bodies)
        body->integrate(deltaTime);

    for (cyclone::CollisionSphere* sphere : m_spheres)
        sphere->calculateInternals();

    m_contacts.reset(MaxContacts);
    m_contacts.friction    = 0.9f;
    m_contacts.restitution = 0.3f;
    m_contacts.tolerance   = 0.1f;

    for (cyclone::CollisionSphere* sphere : m_spheres)
    {
        if (!m_contacts.hasMoreContacts())
            break;
        cyclone::CollisionDetector::sphereAndHalfSpace(*sphere, m_ground, &m_contacts);
    }

    m_resolver.resolveContacts(m_contacts.contactArray, m_contacts.contactCount, deltaTime);
}