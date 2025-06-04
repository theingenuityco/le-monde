#include "tileset.hpp"
#include "camera.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp"
#include "tiles/tile_dirt.hpp"
#include "tiles/tile_water.hpp"
#include <algorithm>
#include <cmath>

Tileset::Tileset(b2Vec2 worldPos, b2Vec2 worldSz)
    : Entity(EntityType::Entity2D), worldPosition(worldPos),
      worldSize(worldSz) {

  tilesX = static_cast<int>(worldSize.x / Constants::TILE_SIZE.x);
  tilesY = static_cast<int>(worldSize.y / Constants::TILE_SIZE.y);

  // Initialize chunk manager
  chunkManager = std::make_unique<ChunkManager>(this, worldPosition, worldSize);

  TraceLog(LOG_INFO, "🏗️  Tileset initialized with chunk system: %dx%d grid",
           tilesX, tilesY);
  TraceLog(LOG_INFO, "   Total potential tiles: %d (managed by chunks)",
           tilesX * tilesY);
  TraceLog(LOG_INFO, "   Chunk size: %dx%d tiles per chunk", CHUNK_SIZE,
           CHUNK_SIZE);
}

void Tileset::ready() {
  TraceLog(LOG_INFO, "🏗️  Tileset ready with chunk-based tile management");
}

void Tileset::update() {
  // Get camera information for chunk management
  Game &game = Game::getInstance();
  GameCamera *camera = game.gameCamera;

  if (camera) {
    // Calculate camera world position and view size
    Vector2 screenTarget = camera->camera.target;
    float zoom = camera->camera.zoom;

    // SAFETY: Prevent division by extremely small zoom values
    const float MIN_SAFE_ZOOM = 0.0001f;
    if (zoom < MIN_SAFE_ZOOM) {
      zoom = MIN_SAFE_ZOOM;
    }

    // Convert screen coordinates to world coordinates
    b2Vec2 cameraWorldPos = {
        static_cast<float>((screenTarget.x) / Coordinate::PPM),
        static_cast<float>((screenTarget.y) / Coordinate::PPM)};

    // Calculate view size in world units based on screen size and zoom
    b2Vec2 viewSize = {
        static_cast<float>((GetScreenWidth() / zoom) / Coordinate::PPM),
        static_cast<float>((GetScreenHeight() / zoom) / Coordinate::PPM)};

    // Debug logging for first few updates
    static int updateCount = 0;
    updateCount++;
    if (updateCount <= 3) {
      TraceLog(LOG_INFO, "🎯 Tileset Update #%d:", updateCount);
      TraceLog(LOG_INFO, "   Screen target: (%.2f, %.2f)", screenTarget.x,
               screenTarget.y);
      TraceLog(LOG_INFO, "   Camera world pos: (%.2f, %.2f)", cameraWorldPos.x,
               cameraWorldPos.y);
      TraceLog(LOG_INFO, "   Zoom: %.6f", zoom);
      TraceLog(LOG_INFO, "   View size (world): (%.2f, %.2f)", viewSize.x,
               viewSize.y);
      TraceLog(LOG_INFO, "   World position: (%.2f, %.2f)", worldPosition.x,
               worldPosition.y);
      TraceLog(LOG_INFO, "   World size: (%.2f, %.2f)", worldSize.x,
               worldSize.y);
    }

    // Update chunk manager
    chunkManager->update(cameraWorldPos, viewSize, zoom);
  }
}

void Tileset::draw() {
  // Get camera information for rendering
  Game &game = Game::getInstance();
  GameCamera *camera = game.gameCamera;

  if (camera) {
    // Calculate camera world position and view size
    Vector2 screenTarget = camera->camera.target;
    float zoom = camera->camera.zoom;

    // SAFETY: Prevent division by extremely small zoom values
    const float MIN_SAFE_ZOOM = 0.0001f;
    if (zoom < MIN_SAFE_ZOOM) {
      zoom = MIN_SAFE_ZOOM;
    }

    // Convert screen coordinates to world coordinates
    b2Vec2 cameraWorldPos = {
        static_cast<float>((screenTarget.x) / Coordinate::PPM),
        static_cast<float>((screenTarget.y) / Coordinate::PPM)};

    // Calculate view size in world units based on screen size and zoom
    b2Vec2 viewSize = {
        static_cast<float>((GetScreenWidth() / zoom) / Coordinate::PPM),
        static_cast<float>((GetScreenHeight() / zoom) / Coordinate::PPM)};

    // Render using chunk manager
    chunkManager->render(cameraWorldPos, viewSize, zoom);
  }
}

Tile *Tileset::getTileAt(int gridX, int gridY) const {
  if (!isValidGridPosition(gridX, gridY)) {
    return nullptr;
  }

  return chunkManager->getTileAt(gridX, gridY);
}

Tile *Tileset::getTileAtWorldPosition(b2Vec2 worldPos) const {
  return chunkManager->getTileAtWorldPosition(worldPos);
}

std::vector<Tile *> Tileset::getTilesInRadius(b2Vec2 centerPos,
                                              float radius) const {
  return chunkManager->getTilesInRadius(centerPos, radius);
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
  chunkManager->regenerateArea(centerPos, radius);
}

void Tileset::initializeTile(int x, int y, std::unique_ptr<Tile> &tilePtr) {
  b2Vec2 tileWorldPos = gridToWorld(x, y);
  b2Vec2 gridPos = {static_cast<float>(x), static_cast<float>(y)};

  // Use the same noise-based generation logic as before
  float noiseScale = 0.05f;
  float waterThreshold = 0.3f;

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
    tilePtr = std::make_unique<TileWater>(tileWorldPos, gridPos);
  } else {
    tilePtr = std::make_unique<TileDirt>(tileWorldPos, gridPos);
  }
}