#include "TrajectoryPredictor.h"

#include "GhostBody.h"
#include "cyclone/contacts.h"

namespace
{
    ::Vector3 positionOf(const GhostBody& ghost)
    {
        const cyclone::Vector3 position = ghost.body.getPosition();
        return { (float)position.x, (float)position.y, (float)position.z };
    }

    bool touchesGround(GhostBody& ghost)
    {
        cyclone::CollisionPlane ground;
        ground.direction = cyclone::Vector3(0, 1, 0);   // vecteur explicite (X/Y échangés dans la lib)
        ground.offset    = 0;

        cyclone::Contact       storage[1];
        cyclone::CollisionData contacts;
        contacts.contactArray = storage;
        contacts.reset(1);

        cyclone::CollisionDetector::sphereAndHalfSpace(ghost.sphere, ground, &contacts);
        return contacts.contactCount > 0;               // détecté seulement, jamais résolu : pas de rebond
    }
}

std::vector<::Vector3> TrajectoryPredictor::predictUntilFirstContact(const ShotSettings& settings) const
{
    GhostBody ghost(settings);

    std::vector<::Vector3> path;
    path.push_back(positionOf(ghost));

    for (int step = 0; step < MaxSteps; ++step)
    {
        ghost.body.integrate(TimeStep);
        ghost.sphere.calculateInternals();
        path.push_back(positionOf(ghost));

        if (touchesGround(ghost))
            break;
    }
    return path;
}