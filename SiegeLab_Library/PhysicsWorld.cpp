#include "PhysicsWorld.h"
#include <algorithm>

namespace
{
    constexpr float ContactFriction = 0.5f;
    constexpr float ContactRestitution = 0.f;
    constexpr float ContactTolerance = 0.1f;

    // boxAndHalfSpace écrit jusqu'à 8 contacts (un par sommet) et, si le buffer se
    // remplit pile, retourne sans appeler addContacts : il faut donc 8 places libres.
    constexpr int BoxPlaneContactsMax = 8;

    bool sameId(EntityId a, EntityId b) { return a.slot == b.slot && a.generation == b.generation; }

    bool isDynamic(const PhysicsRegistration& r) { return r.bodyPtr->getInverseMass() > 0; }
}

PhysicsWorld::PhysicsWorld(unsigned maxContacts)
    : m_contactStorage(std::max(1u, maxContacts))
    , m_resolver(VelocityIterations)
{
    // Le constructeur à plusieurs arguments ne règle pas les deux limites : on les fixe ici.
    m_resolver.setIterations(VelocityIterations, PositionIterations);

    m_contacts.contactArray = m_contactStorage.data();
    m_contacts.reset(static_cast<unsigned>(m_contactStorage.size()));
}

bool PhysicsWorld::isRegistered(EntityId id) const
{
    return std::any_of(m_registrations.begin(), m_registrations.end(),
        [id](const PhysicsRegistration& r) { return sameId(r.id, id); });
}

bool PhysicsWorld::registerSphere(EntityId id, cyclone::RigidBody& body, cyclone::CollisionSphere& sphere)
{
    if (id.slot < 0 || isRegistered(id))
        return false;

    sphere.body = &body;
    PhysicsRegistration reg;
    reg.id = id;
    reg.bodyPtr = &body;
    reg.spherePtr = &sphere;
    m_registrations.push_back(reg);
    return true;
}

bool PhysicsWorld::registerBox(EntityId id, cyclone::RigidBody& body, cyclone::CollisionBox& box)
{
    if (id.slot < 0 || isRegistered(id))
        return false;

    box.body = &body;
    PhysicsRegistration reg;
    reg.id = id;
    reg.bodyPtr = &body;
    reg.boxPtr = &box;
    m_registrations.push_back(reg);
    return true;
}

void PhysicsWorld::registerPlane(const cyclone::CollisionPlane& plane)
{
    m_planes.push_back(plane);
}

bool PhysicsWorld::unregisterObject(EntityId id)
{
    return std::erase_if(m_registrations,
        [id](const PhysicsRegistration& r) { return sameId(r.id, id); }) > 0;
}

bool PhysicsWorld::reserveContacts(int contactsNeeded)
{
    if (m_contacts.contactsLeft >= contactsNeeded)
        return true;

    ++m_lastStepSkippedPairs;
    return false;
}

void PhysicsWorld::step(float deltaTime)
{
    // 1) Intégration : uniquement les corps mobiles (masse inverse > 0).
    for (PhysicsRegistration& r : m_registrations)
        if (isDynamic(r))
            r.bodyPtr->integrate(deltaTime);

    // 2) Internals. Un corps fixe n'est jamais intégré : sa transformation
    //    (lue par le collider) doit être rafraîchie ici.
    for (PhysicsRegistration& r : m_registrations)
    {
        if (!isDynamic(r))
            r.bodyPtr->calculateDerivedData();
        if (r.spherePtr) r.spherePtr->calculateInternals();
        if (r.boxPtr)    r.boxPtr->calculateInternals();
    }

    // 3) Détection. Chaque détecteur est précédé d'une garde de capacité,
    //    et les paires fixe-fixe sont ignorées.
    m_contacts.reset(static_cast<unsigned>(m_contactStorage.size()));
    m_contacts.friction = ContactFriction;
    m_contacts.restitution = ContactRestitution;
    m_contacts.tolerance = ContactTolerance;
    m_lastStepSkippedPairs = 0;

    const std::size_t count = m_registrations.size();

    // sphère / sphère
    for (std::size_t i = 0; i < count; ++i)
        for (std::size_t j = i + 1; j < count; ++j)
        {
            PhysicsRegistration& a = m_registrations[i];
            PhysicsRegistration& b = m_registrations[j];
            if (!a.spherePtr || !b.spherePtr) continue;
            if (!isDynamic(a) && !isDynamic(b)) continue;
            if (!reserveContacts(1)) continue;
            cyclone::CollisionDetector::sphereAndSphere(*a.spherePtr, *b.spherePtr, &m_contacts);
        }

    // boîte / sphère (boîte en premier)
    for (PhysicsRegistration& b : m_registrations)
    {
        if (!b.boxPtr) continue;
        for (PhysicsRegistration& s : m_registrations)
        {
            if (!s.spherePtr) continue;
            if (!isDynamic(b) && !isDynamic(s)) continue;
            if (!reserveContacts(1)) continue;
            cyclone::CollisionDetector::boxAndSphere(*b.boxPtr, *s.spherePtr, &m_contacts);
        }
    }

    // boîte / boîte
    for (std::size_t i = 0; i < count; ++i)
        for (std::size_t j = i + 1; j < count; ++j)
        {
            PhysicsRegistration& a = m_registrations[i];
            PhysicsRegistration& b = m_registrations[j];
            if (!a.boxPtr || !b.boxPtr) continue;
            if (!isDynamic(a) && !isDynamic(b)) continue;
            if (!reserveContacts(1)) continue;
            cyclone::CollisionDetector::boxAndBox(*a.boxPtr, *b.boxPtr, &m_contacts);
        }

    // sphère / plan
    for (PhysicsRegistration& s : m_registrations)
    {
        if (!s.spherePtr || !isDynamic(s)) continue;       // sphère fixe contre plan : fixe-fixe
        for (const cyclone::CollisionPlane& plane : m_planes)
        {
            if (!reserveContacts(1)) continue;
            cyclone::CollisionDetector::sphereAndHalfSpace(*s.spherePtr, plane, &m_contacts);
        }
    }

    // boîte / plan
    for (PhysicsRegistration& b : m_registrations)
    {
        if (!b.boxPtr || !isDynamic(b)) continue;          // boîte fixe contre plan : fixe-fixe
        for (const cyclone::CollisionPlane& plane : m_planes)
        {
            if (!reserveContacts(BoxPlaneContactsMax)) continue;
            cyclone::CollisionDetector::boxAndHalfSpace(*b.boxPtr, plane, &m_contacts);
        }
    }

    // 4) Résolution groupée par Cyclone, puis rafraîchissement des transformations
    //    (la résolution déplace les positions ; le rendu lit la transformation).
    m_resolver.resolveContacts(m_contacts.contactArray, m_contacts.contactCount, deltaTime);

    for (PhysicsRegistration& r : m_registrations)
        r.bodyPtr->calculateDerivedData();
}