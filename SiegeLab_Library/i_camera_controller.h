#pragma once


#include <raylib.h>

#include "input_controller.h"

class ICameraController
{
 public:
  virtual ~ICameraController() = default;

  virtual void     Update(const InputController::InputSnapshot& _inputs,
                          float _duration) = 0;
  virtual Camera3D GetCamera3D() const = 0;
  virtual void     Reset() = 0;
};

