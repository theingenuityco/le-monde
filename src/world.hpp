#include "entities/tileset.hpp"
#include "game.hpp"

class World {
public:
  Game *game;
  Tileset *tileset; // Pointer to the tileset

  World(Game *game);

  void createBackground();
  void createTileset();
  void createInitialSpawner();
  void createInitialFlora(); // New method to create flora

  // Tileset access methods
  Tile *getTileAtWorldPosition(b2Vec2 worldPos) const;
  std::vector<Tile *> getTilesInRadius(b2Vec2 centerPos, float radius) const;
};
