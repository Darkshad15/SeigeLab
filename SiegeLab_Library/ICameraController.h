#pragma once
#include "raylib.h"
#include "InputController.h"

class ICameraController
{

public: 
	virtual ~ICameraController() = default;

	virtual void update(InputController::InputSnapshot& inputs, float duration, Camera* camera) = 0;

	virtual Camera3D getCamera3D() = 0;

	virtual void reset() = 0;
};

