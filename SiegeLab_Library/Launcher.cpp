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

    m_yaw   = std::clamp(m_yaw   + axis(input.key_d, input.key_a) * YawRate   * dt, YawMin,   YawMax);
    m_pitch = std::clamp(m_pitch + axis(input.key_w, input.key_s) * PitchRate * dt, PitchMin, PitchMax);
    m_speed = std::clamp(m_speed + axis(input.key_e, input.key_q) * SpeedRate * dt, SpeedMin, SpeedMax);

    if (input.key_1) m_kind = ProjectileKind::Standard;
    if (input.key_2) m_kind = ProjectileKind::Heavy;      // 1 et 2 ensemble : 2 l'emporte
}

ShotSettings Launcher::shotSettings() const
{
    const float yaw   = degToRad(m_yaw);
    const float pitch = degToRad(m_pitch);

    // Départ : +X. Le pitch le relève vers +Y, puis le yaw le tourne autour de Y
    // (yaw > 0 → vers +Z). Formule fermée : la norme vaut toujours 1.
    //
    // Attention si vous passez par raymath : MatrixRotateY(a) envoie +X vers -Z,
    // il faut donc l'appeler avec -yaw pour que yaw > 0 aille vers +Z.
    ShotSettings s;
    s.origin     = m_origin;
    s.direction  = { std::cos(pitch) * std::cos(yaw),
                     std::sin(pitch),
                     std::cos(pitch) * std::sin(yaw) };
    s.speed          = m_speed;
    s.projectileKind = m_kind;
    return s;
}
