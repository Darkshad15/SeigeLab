#pragma once


#include "i_collision_listener.h"
#include "scene_objects.h"

class DamageSystem : public ICollisionListener
{
 public:
  explicit DamageSystem(SceneObjects* _scene) : m_scene(_scene) {}
  void OnCollision(const CollisionEvent& _event) override;

 private:
  SceneObjects* m_scene;
};

