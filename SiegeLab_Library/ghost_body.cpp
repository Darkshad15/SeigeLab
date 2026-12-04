#include "ghost_body.h"

#include "heavy_projectile.h"
#include "physics_world.h"
#include "standard_projectile.h"

namespace
{
  float kLinearDamping = 0.99f;
  float kAngularDamping = 0.8f;

}  // namespace

GhostBody::GhostBody(const ShotSettings& _shot)
{
  const bool is_heavy = _shot.projectile_kind == ProjectileKind::kHeavy;
  const float mass =
      is_heavy ? HeavyProjectile::kMass : StandardProjectile::kMass;
  const float radius =
      is_heavy ? HeavyProjectile::kRadius : StandardProjectile::kRadius;
  ConfigureBody(mass, radius);

  const ::Vector3 velocity = _shot.InitialVelocity();
  m_body.setPosition(_shot.origin.x, _shot.origin.y, _shot.origin.z);
  m_body.setVelocity(velocity.x, velocity.y, velocity.z);
  m_body.calculateDerivedData();

  m_sphere.body = &m_body;
  m_sphere.radius = radius;
}

void GhostBody::ConfigureBody(float _mass, float _radius)
{
  const float inertia = 0.4f * _mass * _radius * _radius;   // sphère pleine
  cyclone::Matrix3 tensor;
  tensor.setDiagonal(inertia, inertia, inertia);

  m_body.setMass(_mass);
  m_body.setInertiaTensor(tensor);
  m_body.setDamping(kLinearDamping, kAngularDamping);
  m_body.setAcceleration(cyclone::Vector3(0, PhysicsWorld::kGravity, 0));
  m_body.setOrientation(cyclone::Quaternion(1, 0, 0, 0));
  m_body.setAwake(true);
  m_body.setCanSleep(false);
  m_body.clearAccumulators();
}

void GhostBody::Integrate(float _delta_time)
{
  m_body.integrate(_delta_time);
  m_sphere.calculateInternals();
}

cyclone::Vector3 GhostBody::GetPosition() const
{
  return m_body.getPosition();
}

const cyclone::CollisionSphere& GhostBody::GetSphere() const
{
  return m_sphere;
}
