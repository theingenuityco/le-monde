#include "camera.hpp"
#include "constants.hpp"
#include "game.hpp"
#include "gui.hpp"
#include "texture_manager.hpp"
#include "world.hpp"

int main() {
  Game &game = Game::getInstance();
  TextureManager::getInstance().loadAll();
  game.createPhysicsWorld();
  World world(&game, Constants::WORLD_POSITION, Constants::WORLD_SIZE);
  world.createBounds();
  world.createBackground();
  world.createTileset();
  world.createInitialSpawner();

  Gui gui(&game);
  gui.createToolbar();

  // Set initial camera position to world center
  game.gameCamera->setTarget(
      Coordinate::WorldToScreen({world.position.x + world.size.x / 2,
                                 world.position.y + world.size.y / 2}));
  game.start();
  return 0;
}
