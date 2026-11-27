#include "CameraManager.h"
#include "FreeCamera.h"

void CameraManager::update(InputController::InputSnapshot& inputs, float duration, Camera* camera)
{
	m_currentCamera->update(inputs, duration, camera);
}

CameraManager::CameraManager()
{
	m_currentCamera = new FreeCamera();
}

Camera3D CameraManager::getCamera3D()
{
	return m_currentCamera->getCamera3D();
}
