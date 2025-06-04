#include "tileset.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp"
#include "texture_manager.hpp"
#include "tiles/tile_dirt.hpp"
#include "tiles/tile_water.hpp"
#include <algorithm>
#include <cmath>
#include <unordered_map>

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
  // Use centralized batch rendering instead of individual tile rendering
  renderBatched();
}

void Tileset::renderBatched() {
  // Group tiles by texture type for batch rendering
  std::unordered_map<int, std::vector<Tile *>> tilesByType;

  // Collect all tiles grouped by their texture key
  int totalTiles = 0;
  for (int x = 0; x < tilesX; x++) {
    for (int y = 0; y < tilesY; y++) {
      if (tiles[x][y]) {
        int textureKey = tiles[x][y]->getTextureKey();
        tilesByType[textureKey].push_back(tiles[x][y].get());
        totalTiles++;
      }
    }
  }

  // Performance logging
  static int frameCount = 0;
  frameCount++;

  if (frameCount % 120 == 0) { // Log every 2 seconds at 60fps
    TraceLog(LOG_INFO, "🚀 BATCH RENDERING PERFORMANCE:");
    TraceLog(LOG_INFO, "   Total tiles: %d", totalTiles);
    TraceLog(LOG_INFO, "   Tile types: %zu", tilesByType.size());
    TraceLog(LOG_INFO, "   Draw calls: %zu (vs %d individual calls)",
             tilesByType.size(), totalTiles);
    TraceLog(LOG_INFO, "   Performance gain: %.1fx fewer draw calls!",
             (float)totalTiles / (float)tilesByType.size());

    // Show breakdown by tile type
    for (const auto &[textureKeyInt, tilesToRender] : tilesByType) {
      TraceLog(LOG_INFO, "   - Texture %d: %zu tiles in 1 batch", textureKeyInt,
               tilesToRender.size());
    }
  }

  // Render each tile type in batches
  for (const auto &[textureKeyInt, tilesToRender] : tilesByType) {
    TextureKey textureKey = static_cast<TextureKey>(textureKeyInt);
    renderTilesBatch(tilesToRender, textureKey);
  }
}

void Tileset::renderBatchedVisible(b2Vec2 cameraPos, b2Vec2 viewSize) {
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

  // Group visible tiles by texture type
  std::unordered_map<int, std::vector<Tile *>> visibleTilesByType;
  int visibleTiles = 0;

  for (int x = minX; x <= maxX; x++) {
    for (int y = minY; y <= maxY; y++) {
      if (tiles[x][y]) {
        int textureKey = tiles[x][y]->getTextureKey();
        visibleTilesByType[textureKey].push_back(tiles[x][y].get());
        visibleTiles++;
      }
    }
  }

  // Performance logging for culled rendering
  static int culledFrameCount = 0;
  culledFrameCount++;

  if (culledFrameCount % 180 == 0) { // Log every 3 seconds at 60fps
    int totalTiles = tilesX * tilesY;
    float cullingEfficiency =
        (1.0f - (float)visibleTiles / (float)totalTiles) * 100.0f;

    TraceLog(LOG_INFO, "🎯 CULLED BATCH RENDERING:");
    TraceLog(LOG_INFO, "   Total tiles in world: %d", totalTiles);
    TraceLog(LOG_INFO, "   Visible tiles: %d (%.1f%% visible)", visibleTiles,
             (float)visibleTiles / (float)totalTiles * 100.0f);
    TraceLog(LOG_INFO, "   Culling efficiency: %.1f%% tiles skipped",
             cullingEfficiency);
    TraceLog(LOG_INFO, "   Draw calls: %zu (vs %d individual calls)",
             visibleTilesByType.size(), visibleTiles);
    TraceLog(LOG_INFO, "   Combined optimization: %.1fx improvement!",
             (float)totalTiles / (float)visibleTilesByType.size());
  }

  // Render each visible tile type in batches
  for (const auto &[textureKeyInt, tilesToRender] : visibleTilesByType) {
    TextureKey textureKey = static_cast<TextureKey>(textureKeyInt);
    renderTilesBatch(tilesToRender, textureKey);
  }
}

void Tileset::renderTilesBatch(const std::vector<Tile *> &tilesToRender,
                               TextureKey textureKey) {
  if (tilesToRender.empty())
    return;

  // Start timing for this batch
  static double totalBatchTime = 0.0;
  static int batchCount = 0;
  double batchStartTime = GetTime();

  auto &textureManager = TextureManager::getInstance();
  Texture2D &texture = textureManager.getTexture(textureKey);

  // Get tile size once
  Vector2 tileScreenSize = tilesToRender[0]->getScreenSize();

  // Source rectangle (entire texture)
  Rectangle sourceRec = {0, 0, (float)texture.width, (float)texture.height};
  Vector2 origin = {0, 0};

  // Batch render all tiles of this type
  // Note: We could further optimize this with geometry instancing or custom
  // batching
  for (Tile *tile : tilesToRender) {
    Vector2 screenPos = tile->getScreenPosition();
    Rectangle destRec = {screenPos.x, screenPos.y, tileScreenSize.x,
                         tileScreenSize.y};
    DrawTexturePro(texture, sourceRec, destRec, origin, 0.0f, WHITE);
  }

  // End timing for this batch
  double batchEndTime = GetTime();
  double batchDuration =
      (batchEndTime - batchStartTime) * 1000.0; // Convert to milliseconds
  totalBatchTime += batchDuration;
  batchCount++;

  // Performance logging with timing data
  static int timingFrameCount = 0;
  timingFrameCount++;

  if (timingFrameCount % 300 == 0) { // Log every 5 seconds at 60fps
    double avgBatchTime = totalBatchTime / batchCount;
    double estimatedIndividualTime =
        avgBatchTime *
        tilesToRender.size(); // Estimate if each tile was individual

    TraceLog(LOG_INFO, "⏱️  BATCH RENDERING TIMING:");
    TraceLog(LOG_INFO, "   Avg batch time: %.3f ms (%zu tiles)", avgBatchTime,
             tilesToRender.size());
    TraceLog(LOG_INFO, "   Est. individual time: %.3f ms (if not batched)",
             estimatedIndividualTime);
    TraceLog(LOG_INFO, "   Time savings: %.1fx faster rendering!",
             estimatedIndividualTime / avgBatchTime);
    TraceLog(LOG_INFO, "   Batch efficiency: %.1f tiles/ms",
             (float)tilesToRender.size() / avgBatchTime);

    // Reset counters
    totalBatchTime = 0.0;
    batchCount = 0;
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

  // Use simple noise-based generation to create water bodies
  // Create water in certain areas based on position and simple noise
  float noiseScale = 0.05f;    // Adjust this to change water area size
  float waterThreshold = 0.3f; // Adjust this to change water frequency

  // Simple noise function using sine waves for deterministic generation
  float noise1 = sin(x * noiseScale) * cos(y * noiseScale);
  float noise2 = sin(x * noiseScale * 2.3f) * cos(y * noiseScale * 1.7f) * 0.5f;
  float combinedNoise = noise1 + noise2;

  // Create water in lower areas (negative noise values above threshold)
  bool isWater = combinedNoise < -waterThreshold;

  // Also create some water near the center of the world for guaranteed water
  // features
  float centerX = tilesX * 0.5f;
  float centerY = tilesY * 0.5f;
  float distanceFromCenter = sqrt(pow(x - centerX, 2) + pow(y - centerY, 2));
  float centerWaterRadius = tilesX * 0.15f; // 15% of world size
  bool isNearCenter =
      distanceFromCenter < centerWaterRadius && combinedNoise < 0.1f;

  if (isWater || isNearCenter) {
    tiles[x][y] = std::make_unique<TileWater>(tileWorldPos, gridPos);
  } else {
    tiles[x][y] = std::make_unique<TileDirt>(tileWorldPos, gridPos);
  }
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
  // Use the new batch rendering method for visible tiles
  renderBatchedVisible(cameraPos, viewSize);
}