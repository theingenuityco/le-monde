#include "camera.hpp"
#include "constants.hpp"
#include "entities/background.hpp"
#include "entities/creatures/creature.hpp"
#include "entities/creatures/piki.hpp"
#include "entities/wall.hpp"
#include "game.hpp"
#include "genetic_algo.hpp"
#include "world.hpp"
#include <memory>

int main() {
  Game::createPhysicsWorld();
  Game game;
  World world(&game, Constants::WORLD_POSITION, Constants::WORLD_SIZE);
  world.createBounds();
  world.createBackground();
  world.createCreatures();

  // Set initial camera position to world center
  game.gameCamera->setTarget(
      Coordinate::WorldToScreen({world.position.x + world.size.x / 2,
                                 world.position.y + world.size.y / 2}));
  game.start();
  return 0;
}
