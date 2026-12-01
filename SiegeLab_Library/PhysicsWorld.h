#pragma once
#include <array>
#include <vector>
#include "cyclone/body.h"
#include "cyclone/collide_fine.h"
#include "cyclone/contacts.h"

// Boucle Cyclone temporaire : remplacée en M6.
class PhysicsWorld {
public:
    PhysicsWorld();

    void addBody(cyclone::RigidBody* body)          { m_bodies.push_back(body); }
    void addSphere(cyclone::CollisionSphere* sphere) { m_spheres.push_back(sphere); }
    void removeBody(cyclone::RigidBody* body);
    void removeSphere(cyclone::CollisionSphere* sphere);
    void addBox(cyclone::CollisionBox* box)    { m_boxes.push_back(box); }
    void removeBox(cyclone::CollisionBox* box);

    void step(float deltaTime);


private:
    static constexpr unsigned MaxContacts = 256;

    std::vector<cyclone::RigidBody*>       m_bodies;
    std::vector<cyclone::CollisionSphere*> m_spheres;
    cyclone::CollisionPlane                m_ground;
    std::array<cyclone::Contact, MaxContacts> m_contactStorage;
    cyclone::CollisionData                 m_contacts;
    cyclone::ContactResolver               m_resolver{100u, 100u};
    
    std::vector<cyclone::CollisionBox*> m_boxes;

};