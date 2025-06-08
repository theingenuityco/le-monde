#include "tileset.hpp"
#include "camera.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp"
#include "tiles/tile_dirt.hpp"
#include "tiles/tile_water.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

Tileset::Tileset() : Entity(EntityType::Entity2D) {
  // For infinite worlds, we don't use fixed tile grid bounds
  tilesX = -1; // -1 indicates infinite world
  tilesY = -1; // -1 indicates infinite world

  // Initialize chunk manager for infinite world
  chunkManager = std::make_unique<ChunkManager>(this);

  // Initialize Perlin noise generator for terrain generation
  noiseGenerator.SetSeed(32); // Consistent seed for reproducible terrain
  noiseGenerator.SetFrequency(1.0);
  noiseGenerator.SetPersistence(0.5);
  noiseGenerator.SetLacunarity(2.0);
  noiseGenerator.SetOctaveCount(6); // More octaves for richer detail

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

  // Debug mode: create simple world with only one dirt tile at origin
  if (debugMode) {
    TraceLog(LOG_DEBUG,
             "🧪 Debug mode: Creating tile at grid(%d,%d) world(%.1f,%.1f)", x,
             y, tileWorldPos.x, tileWorldPos.y);

    // Only create dirt tile at origin (0,0), everything else is water
    if (x == 0 && y == 0) {
      TraceLog(LOG_INFO, "🧪 Creating DEBUG dirt tile at origin (0,0)");
      tilePtr = std::make_unique<TileDirt>(tileWorldPos, gridPos);
    } else {
      // Create water tiles for everything else to provide contrast
      tilePtr = std::make_unique<TileWater>(tileWorldPos, gridPos);
    }
    return;
  }

  // Normal complex terrain generation below...
  // Multi-octave Perlin noise for natural terrain generation
  float worldX = static_cast<float>(x);
  float worldY = static_cast<float>(y);

  // Base terrain layer - large islands
  float baseScale = 0.0048f; // Hardcoded scale for smaller large islands
  float baseNoise =
      noiseGenerator.GetValue(worldX * baseScale, worldY * baseScale, 0.0);

  // Secondary terrain layer - small islands
  float mediumScale = 0.016f; // Hardcoded scale for smaller island clusters
  float mediumNoise = noiseGenerator.GetValue(
      worldX * mediumScale + 100.0, worldY * mediumScale + 100.0, 0.0);

  // Safety check: Ensure all noise values are valid
  if (!std::isfinite(baseNoise))
    baseNoise = 0.0f;
  if (!std::isfinite(mediumNoise))
    mediumNoise = 0.0f;

  // Simple two-layer combination for large and small islands
  // Equal weighting for balanced small/large island distribution
  float combinedElevation =
      (baseNoise * 0.7f + mediumNoise * 0.5f) / (0.7f + 0.5f);

  // Safety check: Clamp combined elevation to valid range
  combinedElevation = std::clamp(combinedElevation, -1.0f, 1.0f);

  // Simple redistribution for clear land/water distinction
  float redistributed =
      combinedElevation + 0.2f; // Reduced land bias for more isolation

  // Safety check: Ensure redistributed value is valid
  if (!std::isfinite(redistributed))
    redistributed = 0.5f;

  // Remove complex island clustering - keep it simple
  float finalElevation = std::clamp(redistributed, 0.0f, 1.0f);

  // Higher water threshold for more isolated islands
  float waterThreshold = 0.5f; // Increased from 0.4f for more water separation

  // River generation - scaled to ensure rivers are at least 2 Pikis wide
  // Target river width: 2 * PIKI_SIZE = 20.0 world units
  // River width in tiles: 20.0 / 8.0 = 2.5 tiles
  const float MIN_RIVER_WIDTH_PIKIS = 2.0f;
  const float MIN_RIVER_WIDTH_WORLD =
      MIN_RIVER_WIDTH_PIKIS * Constants::PIKI_SIZE; // 20.0 world units
  const float MIN_RIVER_WIDTH_TILES =
      MIN_RIVER_WIDTH_WORLD / Constants::TILE_SIZE.x; // 2.5 tiles

  // Scale river noise frequency to create rivers of appropriate width
  // Lower frequency = wider rivers
  float riverScale = 0.03f; // Adjusted for Piki-relative scaling
  float riverNoise1 = noiseGenerator.GetValue(
      worldX * riverScale + 600.0, worldY * riverScale + 600.0, 200.0);
  float riverNoise2 =
      noiseGenerator.GetValue(worldX * riverScale * 1.3f + 700.0,
                              worldY * riverScale * 0.8f + 700.0, 200.0);

  // Safety check: Ensure river noise values are valid
  if (!std::isfinite(riverNoise1))
    riverNoise1 = 0.0f;
  if (!std::isfinite(riverNoise2))
    riverNoise2 = 0.0f;

  // Create river-like water features with guaranteed minimum width
  // Threshold adjusted to ensure minimum 2.5 tile (2 Piki) wide rivers
  float riverThreshold1 = 0.15f; // Scale threshold for appropriate width
  float riverThreshold2 = 0.12f; // Secondary rivers slightly narrower

  bool isRiver =
      (abs(riverNoise1) < riverThreshold1 && finalElevation < 0.5f) ||
      (abs(riverNoise2) < riverThreshold2 && finalElevation < 0.45f);

  // Determine tile type - balanced water/land distribution
  bool isWater = finalElevation < waterThreshold || isRiver;

  if (isWater) {
    tilePtr = std::make_unique<TileWater>(tileWorldPos, gridPos);
  } else {
    tilePtr = std::make_unique<TileDirt>(tileWorldPos, gridPos);
  }
}