#include "level_builder.h"

#include "block.h"
#include "cage_block.h"
#include "cube_block.h"
#include "pillar_block.h"

namespace
{

template <typename BlockType>
void AddBlock(SceneObjects& _scene, PhysicsWorld& _world)
{
  const EntityId id = _scene.CreateEntity<BlockType>();
  Block* block = static_cast<Block*>(_scene.Get(id));
  if (block == nullptr)   // scène pleine
  {
    return;
  }
  block->ConfigurePhysics();
  block->RegisterPhysics(_world);
}

}  // namespace

void LevelBuilder::BuildPillarCube(SceneObjects& _scene, PhysicsWorld& _world)
{
  AddBlock<PillarBlock>(_scene, _world);
  AddBlock<CubeBlock>(_scene, _world);
}

void LevelBuilder::BuildChainReaction(SceneObjects& _scene,
                                      PhysicsWorld& _world)
{
  BuildPillarCube(_scene, _world);
  AddBlock<CageBlock>(_scene, _world);
}
