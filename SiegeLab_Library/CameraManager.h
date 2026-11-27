#pragma once
#include "raylib.h"
#include "ICameraController.h"
#include "InputController.h"


class CameraManager {
public:
	Camera3D getCamera3D();

	virtual void update(InputController::InputSnapshot& inputs,float duration, Camera* camera);
	CameraManager();

private:
	ICameraController* m_currentCamera;


};