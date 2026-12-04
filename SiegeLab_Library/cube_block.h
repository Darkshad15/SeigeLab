#pragma once

#include "block.h"

class CubeBlock : public Block
{
 public:
  void ConfigurePhysics() override
  {
    m_color = SKYBLUE;
    InitBox(1.5f, cyclone::Vector3(1, 1, 1), cyclone::Vector3(0, 3.5f, 0));
  }
};

