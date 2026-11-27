#include "InputController.h"
#include <raylib.h>


InputController::InputSnapshot InputController::capture() {
	InputSnapshot snapshot;
	snapshot.key_a = false;
	snapshot.key_d = false;


	if (IsKeyDown(KEY_A)) snapshot.key_a = true;
	if (IsKeyDown(KEY_D)) snapshot.key_d = true;

	return snapshot;
}