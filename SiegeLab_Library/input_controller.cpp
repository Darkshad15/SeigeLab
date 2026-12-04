#include "input_controller.h"

#include <raylib.h>

InputController::InputSnapshot InputController::Capture() const
{
  InputSnapshot snapshot;

  // raylib repère les touches par leur position QWERTY : sur AZERTY,
  // KEY_Q est la touche imprimée A, KEY_A la touche Q, KEY_W la touche Z.
  snapshot.key_q = IsKeyDown(KEY_A);
  snapshot.key_d = IsKeyDown(KEY_D);
  snapshot.key_z = IsKeyDown(KEY_W);
  snapshot.key_s = IsKeyDown(KEY_S);
  snapshot.key_a = IsKeyDown(KEY_Q);
  snapshot.key_e = IsKeyDown(KEY_E);
  snapshot.key_1 = IsKeyDown(KEY_ONE);
  snapshot.key_2 = IsKeyDown(KEY_TWO);
  snapshot.key_space = IsKeyDown(KEY_SPACE);
  snapshot.key_kp_add = IsKeyDown(KEY_KP_ADD);
  snapshot.key_kp_sub = IsKeyDown(KEY_KP_SUBTRACT);

  snapshot.mouse_left = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
  snapshot.mouse_delta = GetMouseDelta();
  return snapshot;
}
