#pragma once
#include "raylib.h"


class CameraManager {
public:

	void setActive(controller);

	void update(input, dt);

	Camera3D getCamera3D();
};