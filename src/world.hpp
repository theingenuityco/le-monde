#include "entities/tileset.hpp"
#include "game.hpp"

class World {
public:
  b2Vec2 position;
  b2Vec2 size;
  Game *game;
  Tileset *tileset; // Pointer to the tileset

  World(Game *game, b2Vec2 position, b2Vec2 size);

  void createBounds();
  void createBackground();
  void createTileset();
  // void createCreatures();
  void createInitialSpawner();

  // Tileset access methods
  BaseTile *getTileAtWorldPosition(b2Vec2 worldPos) const;
  std::vector<BaseTile *> getTilesInRadius(b2Vec2 centerPos,
                                           float radius) const;
};
