#pragma once

#include "box2d/box2d.h"
#include "chunk_manager.hpp"
#include "entity.hpp"
#include "raylib.h"
#include "tiles/tile.hpp"
#include <memory>
#include <unordered_set>
#include <vector>

// Forward declarations
class Tile;

class Tileset : public Entity {
private:
  // World properties
  b2Vec2 worldPosition;
  b2Vec2 worldSize;
  int tilesX, tilesY;

  // Chunk-based tile management
  std::unique_ptr<ChunkManager> chunkManager;

public:
  Tileset(b2Vec2 worldPos, b2Vec2 worldSz);
  ~Tileset() = default;

  void ready() override;
  void update() override;
  void draw() override;

  // Tile access methods (now delegated to chunk manager)
  Tile *getTileAt(int gridX, int gridY) const;
  Tile *getTileAtWorldPosition(b2Vec2 worldPos) const;
  std::vector<Tile *> getTilesInRadius(b2Vec2 centerPos, float radius) const;

  // Coordinate conversion
  b2Vec2 worldToGrid(b2Vec2 worldPos) const;
  b2Vec2 gridToWorld(int gridX, int gridY) const;
  bool isValidGridPosition(int gridX, int gridY) const;

  // Area operations
  void regenerateArea(b2Vec2 centerPos, float radius);

  // Access to chunk manager for tile generation
  ChunkManager *getChunkManager() const { return chunkManager.get(); }

  // Tile generation method for chunk manager to use
  void initializeTile(int x, int y, std::unique_ptr<Tile> &tilePtr);

  // Getters
  b2Vec2 getWorldPosition() const { return worldPosition; }
  b2Vec2 getWorldSize() const { return worldSize; }
  int getTilesX() const { return tilesX; }
  int getTilesY() const { return tilesY; }
};