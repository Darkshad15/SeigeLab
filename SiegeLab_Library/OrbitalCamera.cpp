#include "OrbitalCamera.h"
#include "raylib.h"
#include "raymath.h"


void OrbitalCamera::update(InputController::InputSnapshot& inputs, float duration)
{
    if (inputs.key_a) m_yaw -= m_rotationSpeed * duration;
    if (inputs.key_d) m_yaw += m_rotationSpeed * duration;

    if (inputs.mouse_left)
    {
        m_yaw += inputs.mouse_delta.x * sensitivity.x;
        m_pitch += inputs.mouse_delta.y * sensitivity.y;
    }

    // empêche de passer par-dessus le pôle (la caméra se retournerait)
    const float limit = 1.55f; 
    if (m_pitch > limit) m_pitch = limit;
    if (m_pitch < -limit) m_pitch = -limit;

    m_position = {
        m_target.x + m_radius * cosf(m_pitch) * cosf(m_yaw),
        m_target.y + m_radius * sinf(m_pitch),
        m_target.z + m_radius * cosf(m_pitch) * sinf(m_yaw)
    };
}

Camera3D OrbitalCamera::getCamera3D()
{
    Camera3D camera = { 0 };
    camera.position = m_position;// Camera position
    camera.target = m_target;      // Camera looking at point
    camera.up = { 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    camera.fovy = 45.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;             // Camera projection type


    return camera;
}

void OrbitalCamera::reset()
{
}
