#include "LevelBuilder.h"
#include "PillarBlock.h"
#include "CubeBlock.h"

void LevelBuilder::buildPillarCube(SceneObjects& scene, PhysicsWorld& world)
{
    const EntityId pillarId = scene.createEntity<PillarBlock>();
    const EntityId cubeId   = scene.createEntity<CubeBlock>();

    for (EntityId id : { pillarId, cubeId })
    {
        auto* block = dynamic_cast<Block*>(scene.get(id));
        block->configurePhysics();
        block->registerPhysics(id, world);
    }
}