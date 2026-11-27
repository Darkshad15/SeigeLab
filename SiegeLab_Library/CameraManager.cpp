#include "CameraManager.h"
#include "OrbitalCamera.h"

void CameraManager::update(InputController::InputSnapshot& inputs, float duration)
{
	m_currentCamera->update(inputs, duration);
}

CameraManager::CameraManager()
{
	m_currentCamera = new OrbitalCamera();
}

Camera3D CameraManager::getCamera3D()
{
	return m_currentCamera->getCamera3D();
}
