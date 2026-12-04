#pragma once

#include <raylib.h>

#include "i_camera_controller.h"
#include "input_controller.h"

class OrbitalCamera : public ICameraController
{
 public:
  void     Update(const InputController::InputSnapshot& _inputs,
                  float _duration) override;
  Camera3D GetCamera3D() const override;
  void     Reset() override;

 private:
  static constexpr float kPitchLimit = 1.55f;   // évite de passer le pôle

  Vector3 m_position = {10.0f, 10.0f, 10.0f};
  Vector3 m_target = {0.0f, 0.0f, 0.0f};
  Vector2 m_sensitivity = {0.005f, 0.005f};
  float   m_radius = 17.32f;
  float   m_yaw = 0.785f;
  float   m_pitch = 0.615f;
};


