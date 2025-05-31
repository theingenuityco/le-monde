#include "ball.hpp"
#include "camera.hpp"
#include "entities/creature.hpp"
#include "game.hpp"
#include "genetic_algo.hpp"
#include "wall.hpp"
#include "world.hpp"
#include <memory>

int main() {
  Game game;
  World world({-1000, -1000}, {2000, 2000});

  float thickness = 4.0f;

  // Create walls
  Wall wall1({world.position.x, world.position.y}, {thickness, world.size.y},
             world.b2worldId); // Left
  Wall wall2({world.position.x + thickness, world.position.y},
             {world.size.x - (thickness * 2), thickness},
             world.b2worldId); // Top
  Wall wall3({world.position.x + world.size.x - thickness, world.position.y},
             {thickness, world.size.y}, world.b2worldId); // Right
  Wall wall4({world.position.x + thickness,
              world.position.y + world.size.y - thickness},
             {world.size.x - (thickness * 2), thickness},
             world.b2worldId); // Bottom

  // Set initial camera position to world center
  game.gameCamera->setTarget({world.position.x + world.size.x / 2,
                              world.position.y + world.size.y / 2});

  game.addObject(std::make_unique<World>(world));
  game.addObject(std::make_unique<Wall>(wall1));
  game.addObject(std::make_unique<Wall>(wall2));
  game.addObject(std::make_unique<Wall>(wall3));
  game.addObject(std::make_unique<Wall>(wall4));

  GeneticAlgorithm ga(14, 2);
  for (int i = 0; i < 30; i++) {
    for (int j = 0; j < 30; j++) {
      auto creature = std::make_unique<Creature>(
          world.b2worldId, CreatureFamily::PIKI,
          (b2Vec2){-300.0f + i * 20.0f, -300.0f + j * 20.0f},
          b2MakeRot((rand() / (float)RAND_MAX) * 4.0f * M_PI -
                    2.0f * M_PI)); // Random angle between -2π and 2π
      creature->addGenome(ga.acquireGenome());
      game.addObject(std::move(creature));
    }
  }

  game.start();
  return 0;
}
