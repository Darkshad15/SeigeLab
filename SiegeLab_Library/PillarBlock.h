#pragma once
#include "Block.h"

class PillarBlock : public Block {
public:
    void configurePhysics() override
    {
        m_color = LIGHTGRAY;
        initBox(3.f, cyclone::Vector3(1, 3, 1), cyclone::Vector3(0, 1.5f, 0));
    }
};