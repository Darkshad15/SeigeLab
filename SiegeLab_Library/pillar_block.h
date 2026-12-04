#pragma once

#include "block.h"

class PillarBlock : public Block
{
 public:
  void ConfigurePhysics() override
  {
    m_color = LIGHTGRAY;
    InitBox(3.f, cyclone::Vector3(1, 3, 1), cyclone::Vector3(0, 1.5f, 0));
  }
};


