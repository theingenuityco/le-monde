#include "world.hpp"
#include "constants.hpp"
#include "entities/background.hpp"
#include "entities/creatures/piki.hpp"
#include "entities/spawner.hpp"
#include "entities/wall.hpp"
#include "genetic_algo.hpp"

World::World(Game *game, b2Vec2 position, b2Vec2 size)
    : game(game), position(position), size(size) {}

void World::createBounds() {
  float thickness = 4.0f;

  // Create walls
  Wall wall1({position.x, position.y}, {thickness, size.y});
  Wall wall2({position.x + thickness, position.y},
             {size.x - (thickness * 2), thickness});
  Wall wall3({position.x + size.x - thickness, position.y},
             {thickness, size.y});
  Wall wall4({position.x + thickness, position.y + size.y - thickness},
             {size.x - (thickness * 2), thickness});

  game->addEntity(std::make_unique<Wall>(wall1));
  game->addEntity(std::make_unique<Wall>(wall2));
  game->addEntity(std::make_unique<Wall>(wall3));
  game->addEntity(std::make_unique<Wall>(wall4));
}

void World::createBackground() {
  Background background;
  game->addEntity(std::make_unique<Background>(background));
}

void World::createInitialSpawner() {
  Spawner *spawner = new Spawner();
  spawner->position =
      (b2Vec2){position.x + size.x / 2, position.y + size.y / 2};
  spawner->rotation = b2MakeRot(0);
  spawner->family = Constants::Family::Piki;
  game->addEntity(std::unique_ptr<Spawner>(spawner));
}

// void World::createCreatures() {
//   GeneticAlgorithm ga(14, 2);
//   for (int i = 0; i < 12; i++) {
//     for (int j = 0; j < 12; j++) {
//       const b2Vec2 position = {i * 20.0f, j * 20.0f};
//       auto creature = std::make_unique<Piki>(
//           game->physicsWorldId, position,
//           b2MakeRot((rand() / (float)RAND_MAX) * 4.0f * M_PI -
//                     2.0f * M_PI)); // Random angle between -2π and 2π
//       creature->addGenome(ga.acquireGenome());
//       game->addEntity(std::move(creature));
//     }
//   }
// }