#include "Block.h"
#include "PhysicsWorld.h"
#include "rlgl.h"

void Block::initBox(float mass, cyclone::Vector3 size, cyclone::Vector3 center)
{
    const float factor = mass / 12.f;             // boîte pleine : m/12 · (a² + b²)
    cyclone::Matrix3 tensor;
    tensor.setDiagonal(factor * (size.y * size.y + size.z * size.z),
                       factor * (size.x * size.x + size.z * size.z),
                       factor * (size.x * size.x + size.y * size.y));

    m_body.setMass(mass);
    m_body.setInertiaTensor(tensor);
    m_body.setDamping(0.98f, 0.85f);
    m_body.setAcceleration(cyclone::Vector3(0, -9.81f, 0));
    m_body.setPosition(center);
    m_body.setOrientation(cyclone::Quaternion(1, 0, 0, 0));
    m_body.setVelocity(0, 0, 0);
    m_body.setRotation(0, 0, 0);
    m_body.setAwake(true);
    m_body.setCanSleep(false);
    m_body.clearAccumulators();
    m_body.calculateDerivedData();

    m_box.body     = &m_body;
    m_box.halfSize = size * 0.5f;
}

void Block::draw()
{
    float glMatrix[16];
    m_body.getGLTransform(glMatrix);              // position + rotation du corps

    const ::Vector3 origin = { 0.f, 0.f, 0.f };
    const float width  = (float)m_box.halfSize.x * 2.f;
    const float height = (float)m_box.halfSize.y * 2.f;
    const float depth  = (float)m_box.halfSize.z * 2.f;

    rlPushMatrix();
    rlMultMatrixf(glMatrix);
    DrawCube(origin, width, height, depth, m_color);
    DrawCubeWires(origin, width, height, depth, BLACK);
    rlPopMatrix();
}

void Block::registerPhysics(PhysicsWorld& world)
{
    m_world = &world;
    world.addBody(&m_body);
    world.addBox(&m_box);
}

void Block::unregisterColliders()
{
    if (m_world == nullptr)
        return;
    m_world->removeBox(&m_box);
    m_world->removeBody(&m_body);
    m_world = nullptr;
}