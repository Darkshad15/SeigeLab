#pragma once
#include "Projectile.h"

class StandardProjectile : public Projectile {
protected:
    void configurePhysics() override { initPhysics(1.f, 0.28f); }
};