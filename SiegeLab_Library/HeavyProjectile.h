#pragma once
#include "Projectile.h"

class HeavyProjectile : public Projectile {
protected:
    void configurePhysics() override { initPhysics(2.f, 0.36f); }
};