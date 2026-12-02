#pragma once
#include <cstddef>
#include <vector>
#include "EntityID.h"
#include "PhysicsRegistration.h"
#include "cyclone/body.h"
#include "cyclone/collide_fine.h"
#include "cyclone/contacts.h"

class PhysicsWorld {
public:
    static constexpr unsigned DefaultMaxContacts = 256;
    static constexpr unsigned VelocityIterations = 100;
    static constexpr unsigned PositionIterations = 100;

    explicit PhysicsWorld(unsigned maxContacts = DefaultMaxContacts);

    // m_contacts.contactArray pointe vers un membre : pas de copie.
    PhysicsWorld(const PhysicsWorld&) = delete;
    PhysicsWorld& operator=(const PhysicsWorld&) = delete;

    bool registerSphere(EntityId id, cyclone::RigidBody& body, cyclone::CollisionSphere& sphere);
    bool registerBox(EntityId id, cyclone::RigidBody& body, cyclone::CollisionBox& box);
    void registerPlane(const cyclone::CollisionPlane& plane);

    bool unregisterObject(EntityId id);
    bool isRegistered(EntityId id) const;
    std::size_t objectCount() const { return m_registrations.size(); }

    void step(float deltaTime);

    // Diagnostic du dernier step() : couverture des paires.
    bool        lastStepComplete()     const { return m_lastStepSkippedPairs == 0; }
    std::size_t lastStepSkippedPairs() const { return m_lastStepSkippedPairs; }
    unsigned    lastStepContactCount() const { return m_contacts.contactCount; }

private:
    // Vrai s'il reste au moins contactsNeeded places ; sinon compte une paire ignorée.
    bool reserveContacts(int contactsNeeded);

    std::vector<PhysicsRegistration>     m_registrations;
    std::vector<cyclone::CollisionPlane> m_planes;
    std::vector<cyclone::Contact>        m_contactStorage;   // avant m_contacts
    cyclone::CollisionData               m_contacts;
    cyclone::ContactResolver             m_resolver;
    std::size_t                          m_lastStepSkippedPairs = 0;
};