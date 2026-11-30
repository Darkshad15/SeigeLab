#include "InputController.h"
#include "raylib.h"


InputController::InputSnapshot InputController::capture() {
	InputSnapshot snapshot;
	
	for (int i = 0; i < 3; ++i)
		snapshot.keys[i] = IsKeyDown(raylibKeys[i]);
	
	snapshot.key_a = IsKeyDown(KEY_A);
	snapshot.key_d = IsKeyDown(KEY_D);
	snapshot.key_w = IsKeyDown(KEY_W);
	snapshot.key_s = IsKeyDown(KEY_S);
	snapshot.key_q = IsKeyDown(KEY_Q);
	snapshot.key_e = IsKeyDown(KEY_E);
	snapshot.key_1 = IsKeyDown(KEY_ONE);
	snapshot.key_2 = IsKeyDown(KEY_TWO);
	snapshot.mouse_left = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
	snapshot.mouse_delta = GetMouseDelta();
	return snapshot;
}