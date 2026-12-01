#pragma once
#include <vector>

#include "raylib.h"
#include "ShotSettings.h"

class TrajectoryPredictor
{
public:
    static constexpr float TimeStep = 1.f / 60.f;
    static constexpr int   MaxSteps = 600;          // 10 s : évite une boucle infinie

    // Chemin du lancement jusqu'au premier contact (ou jusqu'à MaxSteps).
    std::vector<::Vector3> predictUntilFirstContact(const ShotSettings& settings) const;
};