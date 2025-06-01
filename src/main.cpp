#include "ball.hpp"
#include "camera.hpp"
#include "constants.hpp"
#include "entities/creature.hpp"
#include "entities/piki.hpp"
#include "game.hpp"
#include "genetic_algo.hpp"
#include "wall.hpp"
#include "world.hpp"
#include <memory>

int main() {
  Game::createPhysicsWorld();
  Game game;
  World world;

  float thickness = 4.0f;

  b2Vec2 worldPosition = Constants::WORLD_POSITION;
  b2Vec2 worldSize = Constants::WORLD_SIZE;

  // Create walls
  Wall wall1({worldPosition.x, worldPosition.y},
             {thickness, worldSize.y}); // Left
  Wall wall2({worldPosition.x + thickness, worldPosition.y},
             {worldSize.x - (thickness * 2), thickness}); // Top
  Wall wall3({worldPosition.x + worldSize.x - thickness, worldPosition.y},
             {thickness, worldSize.y}); // Right
  Wall wall4(
      {worldPosition.x + thickness, worldPosition.y + worldSize.y - thickness},
      {worldSize.x - (thickness * 2), thickness}); // Bottom

  // Set initial camera position to world center
  game.gameCamera->setTarget(Coordinate::WorldToScreen(
      {worldPosition.x + worldSize.x / 2, worldPosition.y + worldSize.y / 2}));

  game.addObject(std::make_unique<World>(world));
  game.addObject(std::make_unique<Wall>(wall1));
  game.addObject(std::make_unique<Wall>(wall2));
  game.addObject(std::make_unique<Wall>(wall3));
  game.addObject(std::make_unique<Wall>(wall4));

  GeneticAlgorithm ga(14, 2);
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      const b2Vec2 position = {i * 40.0f, j * 40.0f};
      auto creature = std::make_unique<Pikis>(
          Game::physicsWorldId, CreatureFamily::PIKI, position,
          b2MakeRot((rand() / (float)RAND_MAX) * 4.0f * M_PI -
                    2.0f * M_PI)); // Random angle between -2π and 2π
      creature->addGenome(ga.acquireGenome());
      game.addObject(std::move(creature));
    }
  }

  game.start();
  return 0;
}
