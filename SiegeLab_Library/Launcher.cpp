#include "Launcher.h"

#include <algorithm>
#include <cmath>
#include <numbers>


namespace
{
    constexpr float degToRad(float deg) { return deg * std::numbers::pi_v<float> / 180.f; }
}

Launcher::Launcher(Vector3 origin) : m_origin(origin) {}

void Launcher::aim(const InputController::InputSnapshot& input, float dt)
{
    // touche positive - touche négative : -1, 0 ou +1
    const auto axis = [](bool positive, bool negative)
    {
        return (positive ? 1.f : 0.f) - (negative ? 1.f : 0.f);
    };

    m_yaw   = std::clamp(m_yaw   + axis(input.key_q, input.key_d) * YawRate   * dt, YawMin,   YawMax);
    m_pitch = std::clamp(m_pitch + axis(input.key_z, input.key_s) * PitchRate * dt, PitchMin, PitchMax);
    m_speed = std::clamp(m_speed + axis(input.key_a, input.key_e) * SpeedRate * dt, SpeedMin, SpeedMax);

    if (input.key_1) m_kind = ProjectileKind::Standard;
    if (input.key_2) m_kind = ProjectileKind::Heavy;      // 1 et 2 ensemble : 2 l'emporte
}

ShotSettings Launcher::shotSettings() const
{
    const float yaw   = degToRad(m_yaw);
    const float pitch = degToRad(m_pitch);


    ShotSettings s;
    s.direction = { std::cos(pitch) * std::cos(yaw),
                    std::sin(pitch),
                    std::cos(pitch) * std::sin(yaw) };

    // Le boulet sort de la bouche du canon, pas du pivot.
    s.origin = { m_origin.x + s.direction.x * BarrelLength,
                 m_origin.y + s.direction.y * BarrelLength,
                 m_origin.z + s.direction.z * BarrelLength };

    s.speed          = m_speed;
    s.projectileKind = m_kind;
    return s;
}
