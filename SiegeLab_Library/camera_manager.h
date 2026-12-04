#pragma once
#include <raylib.h>

#include "i_camera_controller.h"
#include "input_controller.h"

class CameraManager
{
 public:
  CameraManager();
  ~CameraManager();

  // Le gestionnaire possède sa caméra : pas de copie.
  CameraManager(const CameraManager&) = delete;
  CameraManager& operator=(const CameraManager&) = delete;

  void     Update(const InputController::InputSnapshot& _inputs,
                  float _duration);
  Camera3D GetCamera3D() const;

 private:
  ICameraController* m_current_camera;
};


