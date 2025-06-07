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
  World world(&game);
  world.createBackground();
  world.createTileset();
  world.createInitialSpawner();
  world.createInitialFlora();

  Gui gui(&game);
  gui.createToolbar();

  // Set initial camera position to origin for infinite world
  game.gameCamera->setTarget(Coordinate::WorldToScreen({0.0f, 0.0f}));
  game.start();
  return 0;
}
