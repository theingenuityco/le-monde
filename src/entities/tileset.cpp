#include "tileset.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp"
#include <algorithm>
#include <cmath>

Tileset::Tileset(b2Vec2 worldPos, b2Vec2 worldSz)
    : Entity(EntityType::Entity2D), worldPosition(worldPos),
      worldSize(worldSz) {

  tilesX = static_cast<int>(worldSize.x / Constants::TILE_SIZE.x);
  tilesY = static_cast<int>(worldSize.y / Constants::TILE_SIZE.y);

  // Initialize 2D vector
  tiles.resize(tilesX);
  for (int x = 0; x < tilesX; x++) {
    tiles[x].resize(tilesY);
  }

  generateTiles();
}

void Tileset::ready() {
  // Initialize all tiles
  for (int x = 0; x < tilesX; x++) {
    for (int y = 0; y < tilesY; y++) {
      if (tiles[x][y]) {
        tiles[x][y]->ready();
      }
    }
  }
}

void Tileset::update() {
  // Only update tiles that need dynamic updates (like water animation)
  // For performance, we could implement a system to only update visible tiles
  for (int x = 0; x < tilesX; x++) {
    for (int y = 0; y < tilesY; y++) {
      if (tiles[x][y]) {
        tiles[x][y]->update();
      }
    }
  }
}

void Tileset::draw() {
  // Simple approach: draw all tiles
  // For 6,400 tiles (80x80), this should be fine performance-wise
  for (int x = 0; x < tilesX; x++) {
    for (int y = 0; y < tilesY; y++) {
      if (tiles[x][y]) {
        tiles[x][y]->draw();
      }
    }
  }
}

void Tileset::generateTiles() {
  for (int x = 0; x < tilesX; x++) {
    for (int y = 0; y < tilesY; y++) {
      initializeTile(x, y);
    }
  }
}

void Tileset::initializeTile(int x, int y) {
  b2Vec2 tileWorldPos = gridToWorld(x, y);
  b2Vec2 gridPos = {static_cast<float>(x), static_cast<float>(y)};

  // Create tile with default GRASS type (will be determined by noise in
  // constructor)
  tiles[x][y] = std::make_unique<Tile>(TileType::GRASS, tileWorldPos, gridPos);
}

Tile *Tileset::getTileAt(int gridX, int gridY) const {
  if (!isValidGridPosition(gridX, gridY)) {
    return nullptr;
  }
  return tiles[gridX][gridY].get();
}

Tile *Tileset::getTileAtWorldPosition(b2Vec2 worldPos) const {
  b2Vec2 gridPos = worldToGrid(worldPos);
  return getTileAt(static_cast<int>(gridPos.x), static_cast<int>(gridPos.y));
}

std::vector<Tile *> Tileset::getTilesInRadius(b2Vec2 centerPos,
                                              float radius) const {
  std::vector<Tile *> result;

  // Calculate grid bounds for the radius
  b2Vec2 minGridPos = worldToGrid({centerPos.x - radius, centerPos.y - radius});
  b2Vec2 maxGridPos = worldToGrid({centerPos.x + radius, centerPos.y + radius});

  int minX = std::max(0, static_cast<int>(minGridPos.x));
  int minY = std::max(0, static_cast<int>(minGridPos.y));
  int maxX = std::min(tilesX - 1, static_cast<int>(maxGridPos.x));
  int maxY = std::min(tilesY - 1, static_cast<int>(maxGridPos.y));

  for (int x = minX; x <= maxX; x++) {
    for (int y = minY; y <= maxY; y++) {
      Tile *tile = getTileAt(x, y);
      if (tile) {
        b2Vec2 tileCenter = tile->getCenter();
        float distance = sqrt(pow(tileCenter.x - centerPos.x, 2) +
                              pow(tileCenter.y - centerPos.y, 2));
        if (distance <= radius) {
          result.push_back(tile);
        }
      }
    }
  }

  return result;
}

b2Vec2 Tileset::worldToGrid(b2Vec2 worldPos) const {
  return {(worldPos.x - worldPosition.x) / Constants::TILE_SIZE.x,
          (worldPos.y - worldPosition.y) / Constants::TILE_SIZE.y};
}

b2Vec2 Tileset::gridToWorld(int gridX, int gridY) const {
  return {worldPosition.x + gridX * Constants::TILE_SIZE.x,
          worldPosition.y + gridY * Constants::TILE_SIZE.y};
}

bool Tileset::isValidGridPosition(int gridX, int gridY) const {
  return gridX >= 0 && gridX < tilesX && gridY >= 0 && gridY < tilesY;
}

void Tileset::setTileType(int gridX, int gridY, TileType type) {
  if (!isValidGridPosition(gridX, gridY)) {
    return;
  }

  b2Vec2 tileWorldPos = gridToWorld(gridX, gridY);
  b2Vec2 gridPos = {static_cast<float>(gridX), static_cast<float>(gridY)};

  // Create new tile with specified type
  tiles[gridX][gridY] = std::make_unique<Tile>(type, tileWorldPos, gridPos);
}

void Tileset::regenerateArea(b2Vec2 centerPos, float radius) {
  // Get tiles in radius and regenerate them
  std::vector<Tile *> tilesToRegenerate = getTilesInRadius(centerPos, radius);

  for (Tile *tile : tilesToRegenerate) {
    if (tile) {
      int gridX = static_cast<int>(tile->gridPosition.x);
      int gridY = static_cast<int>(tile->gridPosition.y);
      initializeTile(gridX, gridY);
    }
  }
}

void Tileset::drawVisibleTiles(b2Vec2 cameraPos, b2Vec2 viewSize) {
  // Calculate which tiles are visible
  b2Vec2 topLeft = {cameraPos.x - viewSize.x * 0.5f,
                    cameraPos.y - viewSize.y * 0.5f};
  b2Vec2 bottomRight = {cameraPos.x + viewSize.x * 0.5f,
                        cameraPos.y + viewSize.y * 0.5f};

  // Add some padding to ensure tiles at screen edges are drawn
  float padding = std::max(Constants::TILE_SIZE.x, Constants::TILE_SIZE.y);
  topLeft.x -= padding;
  topLeft.y -= padding;
  bottomRight.x += padding;
  bottomRight.y += padding;

  // Convert to grid coordinates
  b2Vec2 minGrid = worldToGrid(topLeft);
  b2Vec2 maxGrid = worldToGrid(bottomRight);

  int minX = std::max(0, static_cast<int>(minGrid.x));
  int minY = std::max(0, static_cast<int>(minGrid.y));
  int maxX = std::min(tilesX - 1, static_cast<int>(maxGrid.x));
  int maxY = std::min(tilesY - 1, static_cast<int>(maxGrid.y));

  // Draw only visible tiles
  for (int x = minX; x <= maxX; x++) {
    for (int y = minY; y <= maxY; y++) {
      if (tiles[x][y]) {
        tiles[x][y]->draw();
      }
    }
  }
}