#include "camera_manager.h"

#include "orbital_camera.h"

CameraManager::CameraManager() : m_current_camera(new OrbitalCamera())
{
}

CameraManager::~CameraManager()
{
  delete m_current_camera;
}

void CameraManager::Update(const InputController::InputSnapshot& _inputs,
                           float _duration)
{
  m_current_camera->Update(_inputs, _duration);
}

Camera3D CameraManager::GetCamera3D() const
{
  return m_current_camera->GetCamera3D();
}
