#include "InputController.h"
#include "raylib.h"
#include "cyclone/core.h"


InputController::InputSnapshot InputController::capture() {
	InputSnapshot snapshot;

	
	for (int i = 0; i < E_Key::Count; ++i)
		snapshot.keys[i] = IsKeyDown(raylibKeys[i]);
	
	
	snapshot.key_a = snapshot.keys[A];
	snapshot.key_d = snapshot.keys[D];
	snapshot.key_e = snapshot.keys[E];
	snapshot.key_q = snapshot.keys[Q];
	snapshot.key_s = snapshot.keys[S];
	snapshot.key_z = snapshot.keys[Z];
	snapshot.key_space = snapshot.keys[KEY_Space];
	snapshot.key_1 = snapshot.keys[KEY_1];
	snapshot.key_2 = snapshot.keys[KEY_2];
	
	snapshot.key_kp_add = snapshot.keys[KEY_KP_ADD];
	snapshot.key_kp_sub = snapshot.keys[KEY_KP_SUBTRACT];
	
	
	snapshot.mouse_left = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
	snapshot.mouse_delta = GetMouseDelta();
	return snapshot;
}
