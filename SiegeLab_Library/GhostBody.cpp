#include "GhostBody.h"

GhostBody::GhostBody(const ShotSettings& shot)
{
    const bool  isHeavy = shot.projectileKind == ProjectileKind::Heavy;
    const float mass    = isHeavy ? 2.f   : 1.f;
    const float radius  = isHeavy ? 0.36f : 0.28f;
    const float inertia = 0.4f * mass * radius * radius;   // sphère pleine : 2/5·m·r²

    cyclone::Matrix3 tensor;
    tensor.setDiagonal(inertia, inertia, inertia);

    body.setMass(mass);
    body.setInertiaTensor(tensor);
    body.setDamping(0.99f, 0.8f);
    body.setAcceleration(cyclone::Vector3(0, -9.81f, 0));
    body.setOrientation(cyclone::Quaternion(1, 0, 0, 0));
    body.setAwake(true);
    body.setCanSleep(false);
    body.clearAccumulators();

    body.setPosition(shot.origin.x, shot.origin.y, shot.origin.z);
    const ::Vector3 velocity = shot.initialVelocity();
    body.setVelocity(velocity.x, velocity.y, velocity.z);
    body.calculateDerivedData();

    sphere.body   = &body;
    sphere.radius = radius;
}