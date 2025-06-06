#include "tileset.hpp"
#include "camera.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp"
#include "tiles/tile_dirt.hpp"
#include "tiles/tile_water.hpp"
#include <algorithm>
#include <cmath>

Tileset::Tileset() : Entity(EntityType::Entity2D) {
  // For infinite worlds, we don't use fixed tile grid bounds
  tilesX = -1; // -1 indicates infinite world
  tilesY = -1; // -1 indicates infinite world

  // Initialize chunk manager for infinite world
  chunkManager = std::make_unique<ChunkManager>(this);

  TraceLog(LOG_INFO, "🏗️  Tileset initialized for INFINITE WORLD:");
  TraceLog(LOG_INFO, "   Grid: INFINITE tiles (managed by chunks)");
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
  return {worldPos.x / Constants::TILE_SIZE.x,
          worldPos.y / Constants::TILE_SIZE.y};
}

b2Vec2 Tileset::gridToWorld(int gridX, int gridY) const {
  return {gridX * Constants::TILE_SIZE.x, gridY * Constants::TILE_SIZE.y};
}

bool Tileset::isValidGridPosition(int gridX, int gridY) const {
  // For infinite worlds, all grid positions are valid
  return true;

  // Old bounded world logic:
  // return gridX >= 0 && gridX < tilesX && gridY >= 0 && gridY < tilesY;
}

void Tileset::regenerateArea(b2Vec2 centerPos, float radius) {
  chunkManager->regenerateArea(centerPos, radius);
}

void Tileset::initializeTile(int x, int y, std::unique_ptr<Tile> &tilePtr) {
  b2Vec2 tileWorldPos = gridToWorld(x, y);
  b2Vec2 gridPos = {static_cast<float>(x), static_cast<float>(y)};

  // Use noise-based generation logic for infinite worlds
  float noiseScale = 0.05f;
  float waterThreshold = 0.3f;

  // Simple noise function using sine waves for deterministic generation
  float noise1 = sin(x * noiseScale) * cos(y * noiseScale);
  float noise2 = sin(x * noiseScale * 2.3f) * cos(y * noiseScale * 1.7f) * 0.5f;
  float combinedNoise = noise1 + noise2;

  // Create water in lower areas (negative noise values above threshold)
  bool isWater = combinedNoise < -waterThreshold;

  // Add some additional water features using different noise patterns
  float noiseScale2 = 0.02f;
  float noise3 = sin(x * noiseScale2) * cos(y * noiseScale2 * 1.3f);
  bool isWaterFeature = noise3 < -0.4f && combinedNoise < 0.1f;

  if (isWater || isWaterFeature) {
    tilePtr = std::make_unique<TileWater>(tileWorldPos, gridPos);
  } else {
    tilePtr = std::make_unique<TileDirt>(tileWorldPos, gridPos);
  }
}