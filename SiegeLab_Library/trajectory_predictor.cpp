#include "trajectory_predictor.h"

#include <cyclone/collide_fine.h>
#include <cyclone/contacts.h>

#include "ghost_body.h"

namespace
{

::Vector3 ToRaylibVector(const cyclone::Vector3& _position)
{
  return {static_cast<float>(_position.x), static_cast<float>(_position.y),
          static_cast<float>(_position.z)};
}

bool TouchesGround(const GhostBody& _ghost)
{
  cyclone::CollisionPlane ground;
  // Vecteur explicite : Vector3::X et Y sont échangés dans cette Cyclone.
  ground.direction = cyclone::Vector3(0, 1, 0);
  ground.offset = 0;

  cyclone::Contact contact{};
  cyclone::CollisionData contacts;
  contacts.contactArray = &contact;
  contacts.reset(1);

  cyclone::CollisionDetector::sphereAndHalfSpace(_ghost.GetSphere(), ground,
                                                 &contacts);
  // Détecté seulement, jamais résolu : pas de rebond.
  return contacts.contactCount > 0;
}

}  // namespace

std::vector<::Vector3> TrajectoryPredictor::PredictUntilFirstContact(
    const ShotSettings& _settings) const
{
  GhostBody ghost(_settings);

  std::vector<::Vector3> path;
  path.push_back(ToRaylibVector(ghost.GetPosition()));

  for (int step = 0; step < kMaxSteps; ++step)
  {
    ghost.Integrate(kTimeStep);
    path.push_back(ToRaylibVector(ghost.GetPosition()));
    if (TouchesGround(ghost))
    {
      break;
    }
  }
  return path;
}
