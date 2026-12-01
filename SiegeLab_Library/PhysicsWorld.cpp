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

void PhysicsWorld::removeBox(cyclone::CollisionBox* box)
{
    std::erase(m_boxes, box);
}

void PhysicsWorld::step(float deltaTime)
{
    for (cyclone::RigidBody* body : m_bodies)
        body->integrate(deltaTime);

    for (cyclone::CollisionBox* box : m_boxes)
        box->calculateInternals();
    
    for (cyclone::CollisionSphere* sphere : m_spheres)
        sphere->calculateInternals();
    
    m_contacts.reset(MaxContacts);
    m_contacts.friction    = 0.5f;
    m_contacts.restitution = 0.f;
    m_contacts.tolerance   = 0.1f;

    for (cyclone::CollisionBox* box : m_boxes)
        cyclone::CollisionDetector::boxAndHalfSpace(*box, m_ground, &m_contacts);

    for (std::size_t i = 0; i < m_boxes.size(); ++i)
        for (std::size_t j = i + 1; j < m_boxes.size(); ++j)
            cyclone::CollisionDetector::boxAndBox(*m_boxes[i], *m_boxes[j], &m_contacts);

    for (cyclone::CollisionSphere* sphere : m_spheres)
    {
        cyclone::CollisionDetector::sphereAndHalfSpace(*sphere, m_ground, &m_contacts);
        for (cyclone::CollisionBox* box : m_boxes)
            cyclone::CollisionDetector::boxAndSphere(*box, *sphere, &m_contacts);
    }

    m_resolver.resolveContacts(m_contacts.contactArray, m_contacts.contactCount, deltaTime);
}
