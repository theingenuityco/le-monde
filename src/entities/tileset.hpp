#pragma once

#include "box2d/box2d.h"
#include "entity.hpp"
#include "tile.hpp"
#include <memory>
#include <vector>

class Game; // Forward declaration

class Tileset : public Entity {
public:
  std::vector<std::vector<std::unique_ptr<Tile>>> tiles;
  int tilesX, tilesY;
  b2Vec2 worldPosition;
  b2Vec2 worldSize;

  Tileset(b2Vec2 worldPos, b2Vec2 worldSz);

  void ready() override;
  void update() override;
  void draw() override;

  // Tile access methods
  Tile *getTileAt(int gridX, int gridY) const;
  Tile *getTileAtWorldPosition(b2Vec2 worldPos) const;
  std::vector<Tile *> getTilesInRadius(b2Vec2 centerPos, float radius) const;

  // Grid conversion utilities
  b2Vec2 worldToGrid(b2Vec2 worldPos) const;
  b2Vec2 gridToWorld(int gridX, int gridY) const;
  bool isValidGridPosition(int gridX, int gridY) const;

  // Tile modification
  void setTileType(int gridX, int gridY, TileType type);
  void regenerateArea(b2Vec2 centerPos, float radius);

  // Rendering optimization
  void drawVisibleTiles(b2Vec2 cameraPos, b2Vec2 viewSize);

private:
  void generateTiles();
  void initializeTile(int x, int y);
};