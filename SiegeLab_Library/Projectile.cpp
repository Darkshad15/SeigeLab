#include "projectile.h"

#include <raylib.h>

namespace
{

constexpr float kLinearDamping = 0.99f;
constexpr float kAngularDamping = 0.8f;

}  // namespace

void Projectile::InitPhysics(float _mass, float _radius)
{
  const float inertia = 0.4f * _mass * _radius * _radius;   // sphère pleine
  cyclone::Matrix3 tensor;
  tensor.setDiagonal(inertia, inertia, inertia);

  m_body.setMass(_mass);
  m_body.setInertiaTensor(tensor);
  m_body.setDamping(kLinearDamping, kAngularDamping);
  m_body.setAcceleration(cyclone::Vector3(0, PhysicsWorld::kGravity, 0));
  m_body.setOrientation(cyclone::Quaternion(1, 0, 0, 0));
  // Cyclone n'initialise pas isAwake : sans cela integrate() ne fait rien.
  m_body.setAwake(true);
  m_body.setCanSleep(false);
  m_body.clearAccumulators();

  m_sphere.body = &m_body;
  m_sphere.radius = _radius;
}

void Projectile::Fire(const ShotSettings& _shot)
{
  ConfigurePhysics();

  const ::Vector3 velocity = _shot.InitialVelocity();
  m_body.setPosition(_shot.origin.x, _shot.origin.y, _shot.origin.z);
  m_body.setVelocity(velocity.x, velocity.y, velocity.z);
  m_body.calculateDerivedData();
}

void Projectile::Draw()
{
  const cyclone::Vector3 position = m_body.getPosition();
  const ::Vector3 center = {static_cast<float>(position.x),
                            static_cast<float>(position.y),
                            static_cast<float>(position.z)};
  DrawSphere(center, static_cast<float>(m_sphere.radius), BLACK);
}

void Projectile::RegisterPhysics(PhysicsWorld& _world)
{
  m_world = &_world;
  _world.AddBody(&m_body, GetId());
  _world.AddSphere(&m_sphere);
}

void Projectile::UnregisterColliders()
{
  if (m_world == nullptr)
  {
    return;
  }
  m_world->RemoveSphere(&m_sphere);
  m_world->RemoveBody(&m_body);
  m_world = nullptr;
}
