#pragma once


#include "block.h"

class CageBlock : public Block
{
 public:
  void ConfigurePhysics() override
  {
    m_color = ORANGE;
    InitBox(0.f, cyclone::Vector3(0.7f, 1.3f, 1.0f),
            cyclone::Vector3(3.6f, 0.65f, 0));   // masse 0 = corps fixe
  }

  float GetBreakThreshold() const override { return m_break_threshold; }

 private:
  float m_break_threshold = 3.f;   // m/s
};


