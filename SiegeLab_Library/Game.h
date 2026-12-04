#pragma once

#include "camera_manager.h"
#include "damage_system.h"
#include "input_controller.h"
#include "launcher.h"
#include "physics_world.h"
#include "scene_objects.h"
#include "trajectory_predictor.h"

class Game
{
 public:
  Game();
  void Run();

 private:
  void Update(float _delta_time);
  void StepPhysics(float _delta_time);
  void FireProjectile();
  void Draw();

  // Ordre important : la scène désenregistre ses entités auprès du monde
  // à sa destruction, le monde doit donc être détruit après elle.
  InputController     m_input_controller;
  CameraManager       m_camera_manager;
  Launcher            m_launcher;
  TrajectoryPredictor m_predictor;
  PhysicsWorld        m_world;
  SceneObjects        m_scene;
  DamageSystem        m_damage_system;
  float               m_physics_time_bank = 0.f;
};
