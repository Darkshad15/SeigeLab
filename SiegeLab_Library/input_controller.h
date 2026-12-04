#pragma once

#include <raylib.h>

class InputController
{
 public:
  // Les champs portent la lettre imprimée sur un clavier AZERTY.
  struct InputSnapshot
  {
    bool    key_q = false;      // azimut -
    bool    key_d = false;      // azimut +
    bool    key_z = false;      // élévation +
    bool    key_s = false;      // élévation -
    bool    key_a = false;      // vitesse -
    bool    key_e = false;      // vitesse +
    bool    key_1 = false;      // munition standard
    bool    key_2 = false;      // munition lourde
    bool    key_space = false;
    bool    key_kp_add = false;
    bool    key_kp_sub = false;

    bool    mouse_left = false;
    Vector2 mouse_delta = {0.f, 0.f};
  };

  InputSnapshot Capture() const;
};

