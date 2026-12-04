#pragma once

#include "physics_world.h"
#include "scene_objects.h"

class LevelBuilder
{
 public:
  static void BuildPillarCube(SceneObjects& _scene, PhysicsWorld& _world);
  static void BuildChainReaction(SceneObjects& _scene, PhysicsWorld& _world);
};


