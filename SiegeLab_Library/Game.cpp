#include "pch.h"   

#include "game.h"

#include <cstddef>
#include <vector>

#include <raylib.h>

#include "entity_id.h"
#include "heavy_projectile.h"
#include "level_builder.h"
#include "projectile.h"
#include "shot_settings.h"
#include "standard_projectile.h"

namespace
{

float kPhysicsTimeStep = 1.f / 60.f;
// En -X, face au pilier.
Vector3 kLauncherOrigin = {-8.f, 0.4f, 0.f};

EntityId CreateProjectile(SceneObjects& _scene, ProjectileKind _kind)
{
  if (_kind == ProjectileKind::kHeavy)
  {
    return _scene.CreateEntity<HeavyProjectile>();
  }
  return _scene.CreateEntity<StandardProjectile>();
}

void DrawLauncher(const Launcher& _launcher)
{
  const ShotSettings shot = _launcher.GetShotSettings();
  DrawSphere(kLauncherOrigin, 0.4f, DARKGRAY);
  DrawCylinderEx(kLauncherOrigin, shot.origin, 0.2f, 0.2f, 12, GRAY);
}

void DrawTrajectory(const TrajectoryPredictor& _predictor,
                    const Launcher& _launcher)
{
  const std::vector<::Vector3> path =
      _predictor.PredictUntilFirstContact(_launcher.GetShotSettings());
  for (std::size_t i = 1; i < path.size(); ++i)
  {
    DrawLine3D(path[i - 1], path[i], PURPLE);
  }
}

void DrawHud(const Launcher& _launcher)
{
  DrawText(TextFormat("Azimut : %.0f deg", _launcher.GetYawDegrees()),
           10, 10, 20, DARKGRAY);
  DrawText(TextFormat("Elevation : %.0f deg", _launcher.GetPitchDegrees()),
           10, 35, 20, DARKGRAY);
  DrawText(TextFormat("Vitesse : %.1f m/s", _launcher.GetSpeed()),
           10, 60, 20, DARKGRAY);
  DrawText("Espace : tirer", 10, 85, 20, DARKGRAY);
}

}  

Game::Game() : m_launcher(kLauncherOrigin), m_damage_system(&m_scene)
{
  m_world.SetCollisionListener(&m_damage_system);
  LevelBuilder::BuildChainReaction(m_scene, m_world);
}

void Game::Run()
{
  SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
  InitWindow(1000, 700, "Siege Lab");

  while (!WindowShouldClose())
  {
    Update(GetFrameTime());

    BeginDrawing();
    ClearBackground(RAYWHITE);
    Draw();
    EndDrawing();
  }

  CloseWindow();
}

void Game::Update(float _delta_time)
{
  const InputController::InputSnapshot inputs = m_input_controller.Capture();
  m_camera_manager.Update(inputs, _delta_time);
  m_launcher.Aim(inputs, _delta_time);

  if (IsKeyPressed(KEY_SPACE))   // un seul tir même si Espace est maintenu
  {
    FireProjectile();
  }
  StepPhysics(_delta_time);
  m_scene.UpdateAll(_delta_time);
}

void Game::StepPhysics(float _delta_time)
{
  // Pas fixe : l'empilement du pilier est instable avec un pas variable.
  m_physics_time_bank += _delta_time;
  while (m_physics_time_bank >= kPhysicsTimeStep)
  {
    m_world.Step(kPhysicsTimeStep);
    m_physics_time_bank -= kPhysicsTimeStep;
  }
}

void Game::FireProjectile()
{
  const ShotSettings shot = m_launcher.GetShotSettings();
  const EntityId id = CreateProjectile(m_scene, shot.projectile_kind);
  Projectile* projectile = static_cast<Projectile*>(m_scene.Get(id));
  if (projectile == nullptr)   // scène pleine
  {
    return;
  }
  projectile->Fire(shot);
  projectile->RegisterPhysics(m_world);
}

void Game::Draw()
{
  BeginMode3D(m_camera_manager.GetCamera3D());
  DrawGrid(20, 1.f);
  DrawLauncher(m_launcher);
  DrawTrajectory(m_predictor, m_launcher);
  m_scene.DrawAll();
  EndMode3D();
  DrawHud(m_launcher);
}
