#pragma once
#include "raylib.h"


class InputController
{
	enum E_Key
	{
		A = 0,
		D = 1,
		Z = 2, 
		S = 3,
		Q = 4,
		E = 5,
		KEY_1 = 6,
		KEY_2 = 7,
		KEY_kp_add = 8,
		KEY_kp_sub = 9,
		Count
	};
	int raylibKeys[E_Key::Count] = { KEY_Q , KEY_D , KEY_W , KEY_S , KEY_A , KEY_E , KEY_ONE , KEY_TWO , KEY_KP_ADD, KEY_KP_SUBTRACT };
	
public:
	struct InputSnapshot {
		
		bool keys[E_Key::Count] = {};
		bool    key_q = false;            // azimut -
		bool    key_d = false;            // azimut +
		bool    key_z = false;            // élévation +
		bool    key_s = false;            // élévation -
		bool    key_a = false;            // vitesse -
		bool    key_e = false;            // vitesse +
		bool    key_1 = false;            // munition standard
		bool    key_2 = false;            // munition lourde
		bool    key_kp_add = false;
		bool    key_kp_sub = false;
		
		bool    mouse_left  = false;
		Vector2 mouse_delta = {0.f, 0.f};
	};

	InputSnapshot capture();
};