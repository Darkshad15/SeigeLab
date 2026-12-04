#include "physics_world.h"

#include <algorithm>
#include <cstddef>

namespace
{
using Detector = cyclone::CollisionDetector;

constexpr float kFriction = 0.5f;
constexpr float kRestitution = 0.f;
constexpr float kTolerance = 0.1f;

cyclone::Vector3 GetPointVelocity(const cyclone::RigidBody& _body,
                                  const cyclone::Vector3& _point)
{
  return _body.getVelocity() +
         _body.getRotation() % (_point - _body.getPosition());
}

float GetClosingSpeed(const cyclone::Contact& _contact)
{
  cyclone::Vector3 velocity =
      GetPointVelocity(*_contact.body[0], _contact.contactPoint);
  if (_contact.body[1] != nullptr)   // nullptr = décor (le sol)
  {
    velocity -= GetPointVelocity(*_contact.body[1], _contact.contactPoint);
  }
  // Deux corps qui se rapprochent ont une vitesse négative sur la normale.
  return static_cast<float>(-(velocity * _contact.contactNormal));
}

}  // namespace

PhysicsWorld::PhysicsWorld()
{
  // Vecteur explicite : Vector3::X et Y sont échangés dans cette Cyclone.
  m_ground.direction = cyclone::Vector3(0, 1, 0);
  m_ground.offset = 0;
  m_contacts.contactArray = m_contact_storage.data();
}

void PhysicsWorld::AddBody(cyclone::RigidBody* _body, EntityId _id)
{
  m_bodies.push_back(_body);
  m_body_ids[_body] = _id;
}

void PhysicsWorld::RemoveBody(cyclone::RigidBody* _body)
{
  // Une adresse recyclée ne doit pas passer pour une paire déjà en contact.
  std::erase_if(m_previous_pairs, [_body](const BodyPair& _pair)
  {
    return _pair.body_a == _body || _pair.body_b == _body;
  });
  std::erase(m_bodies, _body);
  m_body_ids.erase(_body);
}

void PhysicsWorld::AddSphere(cyclone::CollisionSphere* _sphere)
{
  m_spheres.push_back(_sphere);
}

void PhysicsWorld::RemoveSphere(cyclone::CollisionSphere* _sphere)
{
  std::erase(m_spheres, _sphere);
}

void PhysicsWorld::AddBox(cyclone::CollisionBox* _box)
{
  m_boxes.push_back(_box);
}

void PhysicsWorld::RemoveBox(cyclone::CollisionBox* _box)
{
  std::erase(m_boxes, _box);
}

void PhysicsWorld::SetCollisionListener(ICollisionListener* _listener)
{
  m_collision_listener = _listener;
}

void PhysicsWorld::Step(float _delta_time)
{
  IntegrateBodies(_delta_time);
  RefreshColliders();
  DetectContacts();
  // Avant la résolution : elle annule la vitesse d'approche.
  ComputeClosingSpeeds();
  m_resolver.resolveContacts(m_contacts.contactArray,
                             m_contacts.contactCount, _delta_time);
  NotifyEnterEvents();
}

void PhysicsWorld::IntegrateBodies(float _delta_time)
{
  for (cyclone::RigidBody* body : m_bodies)
  {
    body->integrate(_delta_time);
  }
}

void PhysicsWorld::RefreshColliders()
{
  for (cyclone::CollisionBox* box : m_boxes)
  {
    box->calculateInternals();
  }
  for (cyclone::CollisionSphere* sphere : m_spheres)
  {
    sphere->calculateInternals();
  }
}

void PhysicsWorld::DetectContacts()
{
  m_contacts.reset(kMaxContacts);
  m_contacts.friction = kFriction;
  m_contacts.restitution = kRestitution;
  m_contacts.tolerance = kTolerance;
  DetectBoxContacts();
  DetectSphereContacts();
}

void PhysicsWorld::DetectBoxContacts()
{
  for (cyclone::CollisionBox* box : m_boxes)
  {
    if (box->body->hasFiniteMass())
    {
      Detector::boxAndHalfSpace(*box, m_ground, &m_contacts);
    }
  }
  for (std::size_t i = 0; i < m_boxes.size(); ++i)
  {
    for (std::size_t j = i + 1; j < m_boxes.size(); ++j)
    {
      cyclone::CollisionBox& first = *m_boxes[i];
      cyclone::CollisionBox& second = *m_boxes[j];
      // Deux corps fixes ne se résolvent pas : division par masse nulle.
      if (first.body->hasFiniteMass() || second.body->hasFiniteMass())
      {
        Detector::boxAndBox(first, second, &m_contacts);
      }
    }
  }
}

void PhysicsWorld::DetectSphereContacts()
{
  for (cyclone::CollisionSphere* sphere : m_spheres)
  {
    Detector::sphereAndHalfSpace(*sphere, m_ground, &m_contacts);
    for (cyclone::CollisionBox* box : m_boxes)
    {
      Detector::boxAndSphere(*box, *sphere, &m_contacts);
    }
  }
}

void PhysicsWorld::ComputeClosingSpeeds()
{
  for (unsigned i = 0; i < m_contacts.contactCount; ++i)
  {
    m_closing_speeds[i] = GetClosingSpeed(m_contact_storage[i]);
  }
}

void PhysicsWorld::NotifyEnterEvents()
{
  std::vector<BodyPair> current_pairs;
  for (unsigned i = 0; i < m_contacts.contactCount; ++i)
  {
    const cyclone::Contact& contact = m_contact_storage[i];
    const BodyPair pair{contact.body[0], contact.body[1]};
    current_pairs.push_back(pair);

    if (IsNewPair(pair) && m_collision_listener != nullptr)
    {
      m_collision_listener->OnCollision({GetEntityIdOf(contact.body[0]),
                                         GetEntityIdOf(contact.body[1]),
                                         m_closing_speeds[i]});
    }
  }
  m_previous_pairs = current_pairs;
}

bool PhysicsWorld::IsNewPair(const BodyPair& _pair) const
{
  const auto is_same_pair = [&_pair](const BodyPair& _other)
  {
    return _other.body_a == _pair.body_a && _other.body_b == _pair.body_b;
  };
  return std::none_of(m_previous_pairs.begin(), m_previous_pairs.end(),
                      is_same_pair);
}

EntityId PhysicsWorld::GetEntityIdOf(cyclone::RigidBody* _body) const
{
  const auto found = m_body_ids.find(_body);
  if (found == m_body_ids.end())
  {
    return {-1, 0};
  }
  return found->second;
}
