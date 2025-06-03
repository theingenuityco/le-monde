#include "game.hpp"

class World {
public:
  b2Vec2 position;
  b2Vec2 size;
  Game *game;
  World(Game *game, b2Vec2 position, b2Vec2 size);

  void createBounds();
  void createBackground();
  // void createCreatures();
  void createInitialSpawner();
};
