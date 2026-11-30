#pragma once
#include "raylib.h"


class InputController
{
	enum class E_Key
	{
		A = 0,
		Count
	};
	int raylibKeys[E_Key::Count] = { KEY_A };
public:
	struct InputSnapshot {
		bool    key_a = false;            // azimut -
		bool    key_d = false;            // azimut +
		bool    key_w = false;            // élévation +
		bool    key_s = false;            // élévation -
		bool    key_q = false;            // vitesse -
		bool    key_e = false;            // vitesse +
		bool    key_1 = false;            // munition standard
		bool    key_2 = false;            // munition lourde
		
		bool keys[E_Key::Count];
		bool    mouse_left  = false;
		Vector2 mouse_delta = {0.f, 0.f};
	};

	InputSnapshot capture();
};