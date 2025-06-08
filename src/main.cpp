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

  // Use dummy world for debugging instead of complex terrain generation
  world.createDummyWorld();

  // Comment out the complex world generation for debugging
  // world.createInitialSpawner();
  // world.createInitialFlora();

  Gui gui(&game);
  gui.createToolbar();

  // Set initial camera position to origin for infinite world
  // Note: Camera target is in screen coordinates, world position (0,0) maps to
  // screen (0,0)
  game.gameCamera->setTarget({0.0f, 0.0f});
  game.start();
  return 0;
}
