#pragma once

#include <array>
#include <unordered_map>
#include <vector>

#include <cyclone/body.h>
#include <cyclone/collide_fine.h>
#include <cyclone/contacts.h>

#include "entity_id.h"
#include "i_collision_listener.h"

// Boucle Cyclone temporaire : remplacée en M6.
class PhysicsWorld
{
 public:
  static constexpr float kGravity = -9.81f;

  PhysicsWorld();
  PhysicsWorld(const PhysicsWorld&) = delete;
  PhysicsWorld& operator=(const PhysicsWorld&) = delete;

  void AddBody(cyclone::RigidBody* _body, EntityId _id);
  void RemoveBody(cyclone::RigidBody* _body);
  void AddSphere(cyclone::CollisionSphere* _sphere);
  void RemoveSphere(cyclone::CollisionSphere* _sphere);
  void AddBox(cyclone::CollisionBox* _box);
  void RemoveBox(cyclone::CollisionBox* _box);
  void SetCollisionListener(ICollisionListener* _listener);

  void Step(float _delta_time);

 private:
  struct BodyPair
  {
    cyclone::RigidBody* body_a;
    cyclone::RigidBody* body_b;
  };

  static constexpr unsigned kMaxContacts = 256;
  static constexpr unsigned kSolverIterations = 100;

  void     IntegrateBodies(float _delta_time);
  void     RefreshColliders();
  void     DetectContacts();
  void     DetectBoxContacts();
  void     DetectSphereContacts();
  void     ComputeClosingSpeeds();
  void     NotifyEnterEvents();
  bool     IsNewPair(const BodyPair& _pair) const;
  EntityId GetEntityIdOf(cyclone::RigidBody* _body) const;

  std::vector<cyclone::RigidBody*>          m_bodies;
  std::vector<cyclone::CollisionSphere*>    m_spheres;
  std::vector<cyclone::CollisionBox*>       m_boxes;
  cyclone::CollisionPlane                   m_ground;
  std::array<cyclone::Contact, kMaxContacts> m_contact_storage;
  std::array<float, kMaxContacts>           m_closing_speeds{};
  cyclone::CollisionData                    m_contacts;
  cyclone::ContactResolver                  m_resolver{kSolverIterations,
                                                       kSolverIterations};

  std::unordered_map<cyclone::RigidBody*, EntityId> m_body_ids;
  std::vector<BodyPair>                             m_previous_pairs;
  ICollisionListener*                               m_collision_listener =
      nullptr;
};
