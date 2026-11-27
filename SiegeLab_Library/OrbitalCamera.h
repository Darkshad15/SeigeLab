#pragma once
#include "ICameraController.h"
#include "InputController.h"
#include "raylib.h"

class OrbitalCamera : public ICameraController
{
public:

	virtual void update(InputController::InputSnapshot& inputs, float duration) override;
	Camera3D getCamera3D() override;

private:
	Vector3 m_position = { 10.0f, 10.0f, 10.0f };
	Vector2 sensitivity = { 0.005f, 0.005f };
	Vector2 lookRotation = { 0 };
	Vector2 lean = { 0 };
	Vector3 m_target = { 0.0f, 0.0f, 0.0f };
	float m_radius = 17.32f;        
	float m_yaw = 0.785f;           
	float m_pitch = 0.615f;         
	float m_rotationSpeed = 1.5f;   
	
	void reset() override;
};

