#pragma once


#include "InputController.h"
#include "ShotSettings.h"


class Launcher
{
public:
    static constexpr float YawMin   = -30.f,  YawMax   = 30.f;   // degrés
    static constexpr float PitchMin =   5.f,  PitchMax = 55.f;   // degrés
    static constexpr float SpeedMin =   8.f,  SpeedMax = 22.f;   // m/s

    static constexpr float YawRate   = 30.f;   // °/s
    static constexpr float PitchRate = 30.f;   // °/s
    static constexpr float SpeedRate =  5.f;   // (m/s)/s

    static constexpr float BarrelLength = 2.f;   // m, du pivot à la bouche
    
    explicit Launcher(Vector3 origin = {0.f, 0.f, 0.f});

    void         aim(const InputController::InputSnapshot& input, float dt);
    ShotSettings shotSettings() const;

    float yawDegrees()   const { return m_yaw; }
    float pitchDegrees() const { return m_pitch; }
    float speed()        const { return m_speed; }

private:
    Vector3        m_origin;
    float          m_yaw   = 0.f;     // degrés
    float          m_pitch = 30.f;    // degrés
    float          m_speed = 15.f;    // m/s
    ProjectileKind m_kind  = ProjectileKind::Standard;
};