#pragma once
#include "raylib.h"

class ICameraController
{

public: 
	virtual ~ICameraController() = default;

	virtual void update(float dt) = 0;

	virtual Camera3D getCamera3D() = 0;

	virtual void reset() = 0;
};

