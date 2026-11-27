#include "InputController.h"
#include <raylib.h>


InputController::InputSnapshot InputController::capture() {
	InputSnapshot snapshot;
	snapshot.key_a = IsKeyDown(KEY_A);
	snapshot.key_d = IsKeyDown(KEY_D);
	snapshot.mouse_left = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
	snapshot.mouse_delta = GetMouseDelta();

	return snapshot;
}