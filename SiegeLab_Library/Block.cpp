#include "block.h"

#include <raylib.h>
#include <rlgl.h>

namespace
{

float kLinearDamping = 0.98f;
float kAngularDamping = 0.85f;

}  

void Block::InitBox(float _mass, const cyclone::Vector3& _size,
                    const cyclone::Vector3& _center)
{
  const bool is_fixed = _mass <= 0.f;
  if (is_fixed)
  {
    SetFixedMass();
  }
  else
  {
    SetSolidBoxMass(_mass, _size);
  }
  // Sans gravité : integrate() ferait tomber un corps de masse infinie.
  ResetBodyState(_center, is_fixed ? 0.f : PhysicsWorld::kGravity);

  m_box.body = &m_body;
  m_box.halfSize = _size * 0.5f;
}

void Block::SetFixedMass()
{
  cyclone::Matrix3 zero_inertia;
  zero_inertia.setDiagonal(0, 0, 0);
  m_body.setInverseMass(0);
  m_body.setInverseInertiaTensor(zero_inertia);
}

void Block::SetSolidBoxMass(float _mass, const cyclone::Vector3& _size)
{
  const float factor = _mass / 12.f;   // boîte pleine : m/12 * (a² + b²)
  cyclone::Matrix3 tensor;
  tensor.setDiagonal(factor * (_size.y * _size.y + _size.z * _size.z),
                     factor * (_size.x * _size.x + _size.z * _size.z),
                     factor * (_size.x * _size.x + _size.y * _size.y));
  m_body.setMass(_mass);
  m_body.setInertiaTensor(tensor);
}

void Block::ResetBodyState(const cyclone::Vector3& _center, float _gravity)
{
  m_body.setDamping(kLinearDamping, kAngularDamping);
  m_body.setAcceleration(cyclone::Vector3(0, _gravity, 0));
  m_body.setPosition(_center);
  m_body.setOrientation(cyclone::Quaternion(1, 0, 0, 0));
  m_body.setVelocity(0, 0, 0);
  m_body.setRotation(0, 0, 0);
  m_body.setAwake(true);
  m_body.setCanSleep(false);
  m_body.clearAccumulators();
  m_body.calculateDerivedData();
}

void Block::Draw()
{
  float gl_matrix[16] = {};
  m_body.getGLTransform(gl_matrix);   // position + rotation du corps

  const cyclone::Vector3 size = m_box.halfSize * 2.f;
  const ::Vector3 origin = {0.f, 0.f, 0.f};
  const float width = static_cast<float>(size.x);
  const float height = static_cast<float>(size.y);
  const float depth = static_cast<float>(size.z);

  rlPushMatrix();
  rlMultMatrixf(gl_matrix);
  DrawCube(origin, width, height, depth, m_color);
  DrawCubeWires(origin, width, height, depth, BLACK);
  rlPopMatrix();
}

void Block::RegisterPhysics(PhysicsWorld& _world)
{
  m_world = &_world;
  _world.AddBody(&m_body, GetId());
  _world.AddBox(&m_box);
}

void Block::UnregisterColliders()
{
  if (m_world == nullptr)
  {
    return;
  }
  m_world->RemoveBox(&m_box);
  m_world->RemoveBody(&m_body);
  m_world = nullptr;
}
