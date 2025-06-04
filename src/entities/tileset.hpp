#pragma once

#include "box2d/box2d.h"
#include "entity.hpp"
#include "texture_manager.hpp"
#include "tiles/base_tile.hpp"
#include <memory>
#include <unordered_map>
#include <vector>

class Game; // Forward declaration

class Tileset : public Entity {
public:
  std::vector<std::vector<std::unique_ptr<BaseTile>>> tiles;
  int tilesX, tilesY;
  b2Vec2 worldPosition;
  b2Vec2 worldSize;

  Tileset(b2Vec2 worldPos, b2Vec2 worldSz);

  void ready() override;
  void update() override;
  void draw() override;

  // Tile access methods
  BaseTile *getTileAt(int gridX, int gridY) const;
  BaseTile *getTileAtWorldPosition(b2Vec2 worldPos) const;
  std::vector<BaseTile *> getTilesInRadius(b2Vec2 centerPos,
                                           float radius) const;

  // Grid conversion utilities
  b2Vec2 worldToGrid(b2Vec2 worldPos) const;
  b2Vec2 gridToWorld(int gridX, int gridY) const;
  bool isValidGridPosition(int gridX, int gridY) const;

  // Tile modification
  void regenerateArea(b2Vec2 centerPos, float radius);

  // Rendering optimization
  void drawVisibleTiles(b2Vec2 cameraPos, b2Vec2 viewSize);

private:
  void generateTiles();
  void initializeTile(int x, int y);

  // Batch rendering
  void renderBatched();
  void renderBatchedVisible(b2Vec2 cameraPos, b2Vec2 viewSize);
  void renderTilesBatch(const std::vector<BaseTile *> &tilesToRender,
                        TextureKey textureKey);
};