#pragma once


#include <cyclone/body.h>
#include <cyclone/collide_fine.h>

#include "shot_settings.h"

// Corps temporaire : jamais enregistré dans le monde ni dans la scène.
class GhostBody
{
 public:
  explicit GhostBody(const ShotSettings& _shot);

  // m_sphere pointe vers m_body : une copie pointerait vers l'ancien corps.
  GhostBody(const GhostBody&) = delete;
  GhostBody& operator=(const GhostBody&) = delete;

  void                            Integrate(float _delta_time);
  cyclone::Vector3                GetPosition() const;
  const cyclone::CollisionSphere& GetSphere() const;

 private:
  void ConfigureBody(float _mass, float _radius);

  cyclone::RigidBody       m_body;
  cyclone::CollisionSphere m_sphere;
};
