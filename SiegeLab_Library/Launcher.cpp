#include "launcher.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace
{
  
  float DegToRad(float _degrees)
{
  return _degrees * std::numbers::pi_v<float> / 180.f;
}

// touche positive - touche négative : -1, 0 ou +1
float Axis(bool _positive, bool _negative)
{
  return (_positive ? 1.f : 0.f) - (_negative ? 1.f : 0.f);
}

}  // namespace

Launcher::Launcher(Vector3 _origin) : m_origin(_origin)
{
}

void Launcher::Aim(const InputController::InputSnapshot& _input,
                   float _delta_time)
{
  const float yaw_delta = Axis(_input.key_d, _input.key_q) * kYawRate;
  const float pitch_delta = Axis(_input.key_z, _input.key_s) * kPitchRate;
  const float speed_delta = Axis(_input.key_e, _input.key_a) * kSpeedRate;

  m_yaw = std::clamp(m_yaw + yaw_delta * _delta_time, kYawMin, kYawMax);
  m_pitch = std::clamp(m_pitch + pitch_delta * _delta_time,
                       kPitchMin, kPitchMax);
  m_speed = std::clamp(m_speed + speed_delta * _delta_time,
                       kSpeedMin, kSpeedMax);

  if (_input.key_1)
  {
    m_kind = ProjectileKind::kStandard;
  }
  if (_input.key_2)   // 1 et 2 ensemble : 2 l'emporte
  {
    m_kind = ProjectileKind::kHeavy;
  }
}

ShotSettings Launcher::GetShotSettings() const
{
  const float yaw = DegToRad(m_yaw);
  const float pitch = DegToRad(m_pitch);

  ShotSettings shot;
  shot.direction = {std::cos(pitch) * std::cos(yaw), std::sin(pitch),
                    std::cos(pitch) * std::sin(yaw)};

  // Le boulet sort de la bouche du canon, pas du pivot.
  shot.origin = {m_origin.x + shot.direction.x * kBarrelLength,
                 m_origin.y + shot.direction.y * kBarrelLength,
                 m_origin.z + shot.direction.z * kBarrelLength};

  shot.speed = m_speed;
  shot.projectile_kind = m_kind;
  return shot;
}
