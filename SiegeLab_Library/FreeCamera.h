#pragma once
#include "ICameraController.h"
#include "InputController.h"
#include "raylib.h"

class FreeCamera : public ICameraController
{
public:

	virtual void update(InputController::InputSnapshot& inputs, float duration, Camera* camera) override;
	Camera3D getCamera3D() override;

private:
	Vector3 m_position = { 10.0f, 10.0f, 10.0f };
	Vector2 sensitivity = { 0.001f, 0.001f };
	Vector2 lookRotation = { 0 };
	Vector2 lean = { 0 };

	
	void reset() override;
};

