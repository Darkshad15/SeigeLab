#pragma once
#include "raylib.h"

class InputController
{
public:
	struct InputSnapshot {
		bool key_a;
		bool key_d;
		bool mouse_left;
		Vector2 mouse_delta;
	};

	InputSnapshot capture();
};

