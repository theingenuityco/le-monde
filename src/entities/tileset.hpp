#pragma once

#include "box2d/box2d.h"
#include "entity.hpp"
#include "raylib.h"
#include "texture_manager.hpp"
#include "tiles/tile.hpp"
#include <memory>
#include <unordered_map>
#include <vector>

class Game; // Forward declaration
class Camera2D;

class Tileset : public Entity {
public:
  std::vector<std::vector<std::unique_ptr<Tile>>> tiles;
  int tilesX, tilesY;
  b2Vec2 worldPosition;
  b2Vec2 worldSize;

  static constexpr float TILES_WIDTH = 64;
  static constexpr float TILES_HEIGHT = 64;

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
  void regenerateArea(b2Vec2 centerPos, float radius);

  // Rendering optimization
  void drawVisibleTiles(b2Vec2 cameraPos, b2Vec2 viewSize);

  void generateTileset();

  void drawTiles(Camera2D *camera);

private:
  void generateTiles();
  void initializeTile(int x, int y);

  // Batch rendering
  void renderBatched();
  void renderBatchedVisible(b2Vec2 cameraPos, b2Vec2 viewSize);
  void renderTilesBatch(const std::vector<Tile *> &tilesToRender,
                        TextureKey textureKey);

  void generateBaseTileColor(int x, int y, float frequency, float lacunarity,
                             float gain, int octaves, int offsetX, int offsetY,
                             Color &topColor, Color &midColor,
                             Color &bottomColor);

  void drawTilesBatched(Camera2D *camera);

  void regenerateTilesBatch(Tile *tile);
};