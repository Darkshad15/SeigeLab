#include "orbital_camera.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>

void OrbitalCamera::Update(const InputController::InputSnapshot& _inputs,
                           float /*_duration*/)
{
  if (_inputs.mouse_left)
  {
    m_yaw += _inputs.mouse_delta.x * m_sensitivity.x;
    m_pitch += _inputs.mouse_delta.y * m_sensitivity.y;
  }
  // Sans cette limite, la caméra se retournerait au-dessus du pôle.
  m_pitch = std::clamp(m_pitch, -kPitchLimit, kPitchLimit);

  const float horizontal_radius = m_radius * std::cos(m_pitch);
  m_position = {m_target.x + horizontal_radius * std::cos(m_yaw),
                m_target.y + m_radius * std::sin(m_pitch),
                m_target.z + horizontal_radius * std::sin(m_yaw)};
}

Camera3D OrbitalCamera::GetCamera3D() const
{
  Camera3D camera = {};
  camera.position = m_position;
  camera.target = m_target;
  camera.up = {0.0f, 1.0f, 0.0f};
  camera.fovy = 45.0f;
  camera.projection = CAMERA_PERSPECTIVE;
  return camera;
}

void OrbitalCamera::Reset()
{
}
