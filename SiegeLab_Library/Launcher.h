#pragma once
#include <raylib.h>

#include "input_controller.h"
#include "shot_settings.h"

class Launcher
{
 public:
  static constexpr float kYawMin = -30.f;     // degrés
  static constexpr float kYawMax = 30.f;
  static constexpr float kPitchMin = 5.f;     // degrés
  static constexpr float kPitchMax = 55.f;
  static constexpr float kSpeedMin = 8.f;     // m/s
  static constexpr float kSpeedMax = 22.f;

  static constexpr float kYawRate = 30.f;     // °/s
  static constexpr float kPitchRate = 30.f;   // °/s
  static constexpr float kSpeedRate = 5.f;    // (m/s)/s

  static constexpr float kBarrelLength = 2.f; // m, du pivot à la bouche

  explicit Launcher(Vector3 _origin = {0.f, 0.f, 0.f});

  void Aim(const InputController::InputSnapshot& _input, float _delta_time);
  ShotSettings GetShotSettings() const;

  float GetYawDegrees() const { return m_yaw; }
  float GetPitchDegrees() const { return m_pitch; }
  float GetSpeed() const { return m_speed; }

 private:
  Vector3        m_origin;
  float          m_yaw = 0.f;     // degrés
  float          m_pitch = 30.f;  // degrés
  float          m_speed = 15.f;  // m/s
  ProjectileKind m_kind = ProjectileKind::kStandard;
};


