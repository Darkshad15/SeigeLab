#pragma once

#include <vector>

#include <raylib.h>

#include "shot_settings.h"

class TrajectoryPredictor
{
 public:
  static constexpr float kTimeStep = 1.f / 60.f;
  static constexpr int   kMaxSteps = 600;   // 10 s : évite une boucle infinie

  // Chemin du lancement jusqu'au premier contact (ou jusqu'à kMaxSteps).
  std::vector<::Vector3> PredictUntilFirstContact(
      const ShotSettings& _settings) const;
};

