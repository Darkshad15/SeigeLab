#pragma once
#include "Block.h"

class CubeBlock : public Block {
public:
    void configurePhysics() override
    {
        m_color = SKYBLUE;
        initBox(1.5f, cyclone::Vector3(1, 1, 1), cyclone::Vector3(0, 3.5f, 0));
    }
};