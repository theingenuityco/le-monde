#include "chunk_manager.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp"
#include "texture_manager.hpp"
#include "tile_chunk.hpp"
#include "tileset.hpp"
#include <algorithm>
#include <cmath>

// ChunkManager Implementation
ChunkManager::ChunkManager(Tileset *tileset)
    : parentTileset(tileset), lastCameraPos({0, 0}), cameraVelocity({0, 0}),
      hasPreviousCameraPos(false), framesSinceCleanup(0), totalRenderTime(0.0),
      renderCalls(0) {

  // For infinite worlds, we don't need to calculate bounds
  worldChunksX = -1; // -1 indicates infinite world
  worldChunksY = -1; // -1 indicates infinite world

  TraceLog(LOG_INFO, "🧩 ChunkManager initialized for INFINITE WORLD:");
  TraceLog(LOG_INFO, "   Chunk size: %dx%d tiles", CHUNK_SIZE, CHUNK_SIZE);
  TraceLog(LOG_INFO, "   World: INFINITE (no bounds)");
  TraceLog(LOG_INFO, "   Max active chunks: %d", MAX_ACTIVE_CHUNKS);
}

void ChunkManager::update(b2Vec2 cameraPos, b2Vec2 viewSize, float zoom) {
  // Track camera movement for predictive loading
  if (hasPreviousCameraPos) {
    cameraVelocity.x = cameraPos.x - lastCameraPos.x;
    cameraVelocity.y = cameraPos.y - lastCameraPos.y;
  } else {
    hasPreviousCameraPos = true;
  }
  lastCameraPos = cameraPos;

  // Calculate dynamic loading distance based on view and zoom
  float baseDistance =
      CHUNK_LOAD_DISTANCE * std::max(viewSize.x, viewSize.y) / zoom;

  // Ensure minimum distance to prevent missing adjacent chunks
  float chunkWorldSize = CHUNK_SIZE * Constants::TILE_SIZE.x;
  float minDistance = chunkWorldSize * 1.5f;
  baseDistance = std::max(baseDistance, minDistance);

  // Cap maximum loading distance for performance
  float maxLoadDistance = 1200.0f;
  baseDistance = std::min(baseDistance, maxLoadDistance);

  // Load chunks around current position
  loadChunksAroundPosition(cameraPos, baseDistance);

  // Update physics based on camera position
  if (ENABLE_CHUNK_PHYSICS) {
    updateChunkPhysics(cameraPos);
  }

  // Periodic cleanup to manage memory usage
  framesSinceCleanup++;
  if (framesSinceCleanup >= 180) {
    float unloadDistance = std::min(CHUNK_UNLOAD_DISTANCE *
                                        std::max(viewSize.x, viewSize.y) / zoom,
                                    maxLoadDistance * 2.0f);
    unloadDistantChunks(cameraPos, unloadDistance);
    cleanupOldChunks();
    framesSinceCleanup = 0;
  }
}

void ChunkManager::render(b2Vec2 cameraPos, b2Vec2 viewSize, float zoom) {
  double renderStartTime = GetTime();
  int chunksRendered = 0;
  int totalDrawCalls = 0;

  // Calculate visible chunk area using same logic as loading
  ChunkCoord cameraChunk = worldToChunkCoord(cameraPos);

  float baseDistance =
      CHUNK_LOAD_DISTANCE * std::max(viewSize.x, viewSize.y) / zoom;

  float chunkWorldSize = CHUNK_SIZE * Constants::TILE_SIZE.x;
  float minDistance = chunkWorldSize * 1.5f;
  baseDistance = std::max(baseDistance, minDistance);

  float maxLoadDistance = 1200.0f;
  float renderDistance = std::min(baseDistance, maxLoadDistance);

  // Calculate render radius in chunks with safety buffer
  int renderRadius =
      static_cast<int>(ceil(renderDistance / chunkWorldSize)) + 2;

  int minRenderRadius = static_cast<int>(ceil(std::max(viewSize.x, viewSize.y) /
                                              chunkWorldSize)) +
                        1;
  renderRadius = std::max(renderRadius, minRenderRadius);

  static int renderCallCount = 0;
  renderCallCount++;
  if (renderCallCount <= 3) {
    TraceLog(LOG_INFO, "🧩 Render #%d - Camera chunk: (%d, %d), radius: %d",
             renderCallCount, cameraChunk.x, cameraChunk.y, renderRadius);
    TraceLog(LOG_INFO, "   Render distance: %.2f, Chunk size: %.2f world units",
             renderDistance, chunkWorldSize);
    TraceLog(LOG_INFO, "   View size: (%.2f, %.2f), Zoom: %.4f", viewSize.x,
             viewSize.y, zoom);
  }

  // Render chunks in visible area
  for (int dx = -renderRadius; dx <= renderRadius; dx++) {
    for (int dy = -renderRadius; dy <= renderRadius; dy++) {
      ChunkCoord chunkCoord = {cameraChunk.x + dx, cameraChunk.y + dy};

      if (!isValidChunkCoord(chunkCoord))
        continue;

      TileChunk *chunk = getChunkAt(chunkCoord);
      if (chunk && chunk->isGenerated) {
        if (USE_CHUNK_TEXTURE_OPTIMIZATION) {
          chunk->renderOptimized(); // 1 draw call per chunk
          totalDrawCalls++;
        } else {
          chunk->render(); // Multiple draw calls per chunk
          totalDrawCalls += CHUNK_SIZE * CHUNK_SIZE;
        }
        chunksRendered++;
      }
    }
  }

  // Performance tracking and logging
  double renderEndTime = GetTime();
  totalRenderTime += (renderEndTime - renderStartTime);
  renderCalls++;

  static int logCounter = 0;
  logCounter++;
  if (logCounter % 180 == 0) {
    double avgRenderTime =
        renderCalls > 0 ? (totalRenderTime / renderCalls) * 1000.0 : 0.0;
    int potentialOldDrawCalls = chunksRendered * CHUNK_SIZE * CHUNK_SIZE;

    TraceLog(LOG_INFO, "🧩 CHUNK RENDERING PERFORMANCE:");
    TraceLog(LOG_INFO, "   Optimization: %s",
             USE_CHUNK_TEXTURE_OPTIMIZATION ? "ENABLED" : "DISABLED");
    TraceLog(LOG_INFO, "   Chunks rendered: %d", chunksRendered);
    TraceLog(LOG_INFO, "   Draw calls: %d", totalDrawCalls);
    if (USE_CHUNK_TEXTURE_OPTIMIZATION) {
      TraceLog(LOG_INFO, "   Draw calls (without optimization): %d",
               potentialOldDrawCalls);
      TraceLog(LOG_INFO, "   Performance gain: %.1fx fewer draw calls!",
               potentialOldDrawCalls > 0
                   ? (float)potentialOldDrawCalls / totalDrawCalls
                   : 1.0f);
    }
    TraceLog(LOG_INFO, "   Avg render time: %.3f ms per frame", avgRenderTime);

    logPerformanceStats();
    totalRenderTime = 0.0;
    renderCalls = 0;
  }
}

void ChunkManager::loadChunksAroundPosition(b2Vec2 worldPos, float distance) {
  ChunkCoord centerChunk = worldToChunkCoord(worldPos);

  // Calculate chunk radius based on world distance
  float chunkWorldSize = CHUNK_SIZE * Constants::TILE_SIZE.x;
  int chunkRadius = static_cast<int>(ceil(distance / chunkWorldSize)) + 2;

  int minLoadRadius = static_cast<int>(ceil(distance / chunkWorldSize)) + 1;
  chunkRadius = std::max(chunkRadius, minLoadRadius);

  static int loadCallCount = 0;
  loadCallCount++;
  if (loadCallCount == 1) {
    TraceLog(LOG_INFO, "🧩 Loading chunks around position (%.2f, %.2f)",
             worldPos.x, worldPos.y);
    TraceLog(LOG_INFO, "   Center chunk: (%d, %d)", centerChunk.x,
             centerChunk.y);
    TraceLog(LOG_INFO, "   Distance: %.2f, Radius: %d chunks", distance,
             chunkRadius);
    TraceLog(LOG_INFO, "   Active chunks: %zu/%d", activeChunks.size(),
             MAX_ACTIVE_CHUNKS);
    TraceLog(LOG_INFO, "   World: INFINITE (dynamically loaded)");
  }

  int chunksLoaded = 0;
  int chunksChecked = 0;
  int chunksInvalid = 0;
  int chunksTooFar = 0;

  for (int dx = -chunkRadius; dx <= chunkRadius; dx++) {
    for (int dy = -chunkRadius; dy <= chunkRadius; dy++) {
      ChunkCoord chunkCoord = {centerChunk.x + dx, centerChunk.y + dy};
      chunksChecked++;

      if (!isValidChunkCoord(chunkCoord)) {
        chunksInvalid++;
        if (loadCallCount == 1 && chunksInvalid <= 3) {
          TraceLog(LOG_INFO, "   Chunk (%d, %d) is invalid", chunkCoord.x,
                   chunkCoord.y);
        }
        continue;
      }

      // Calculate actual distance to chunk (edge-to-edge, not center-to-center)
      b2Vec2 chunkWorldPos = chunkCoordToWorld(chunkCoord);
      float chunkSize = CHUNK_SIZE * Constants::TILE_SIZE.x;

      bool cameraInsideChunk = (worldPos.x >= chunkWorldPos.x &&
                                worldPos.x < chunkWorldPos.x + chunkSize &&
                                worldPos.y >= chunkWorldPos.y &&
                                worldPos.y < chunkWorldPos.y + chunkSize);

      float chunkDistance = 0.0f;
      if (cameraInsideChunk) {
        chunkDistance = 0.0f; // Always load if camera is inside
      } else {
        // Distance to nearest edge of chunk
        float dx = std::max(
            0.0f, std::max(chunkWorldPos.x - worldPos.x,
                           worldPos.x - (chunkWorldPos.x + chunkSize)));
        float dy = std::max(
            0.0f, std::max(chunkWorldPos.y - worldPos.y,
                           worldPos.y - (chunkWorldPos.y + chunkSize)));
        chunkDistance = sqrt(dx * dx + dy * dy);
      }

      if (chunkDistance <= distance) {
        // Load chunk if not already active and within memory limits
        if (activeChunks.find(chunkCoord) == activeChunks.end() &&
            activeChunks.size() < MAX_ACTIVE_CHUNKS) {

          b2Vec2 chunkWorldPosition = chunkCoordToWorld(chunkCoord);
          auto chunk =
              std::make_unique<TileChunk>(chunkCoord, chunkWorldPosition);
          chunk->generateTiles(parentTileset);
          activeChunks[chunkCoord] = std::move(chunk);
          chunksLoaded++;

          if (loadCallCount <= 1) {
            TraceLog(LOG_INFO, "🧩 Loaded chunk at (%d, %d) - distance %.2f",
                     chunkCoord.x, chunkCoord.y, chunkDistance);
          }
        }
      } else {
        chunksTooFar++;
        if (loadCallCount == 1 && chunksTooFar <= 3) {
          TraceLog(LOG_INFO, "   Chunk (%d, %d) too far: %.2f > %.2f",
                   chunkCoord.x, chunkCoord.y, chunkDistance, distance);
        }
      }
    }
  }

  if (loadCallCount == 1) {
    TraceLog(LOG_INFO, "🧩 Chunk loading summary:");
    TraceLog(LOG_INFO, "   Checked: %d, Invalid: %d, Too far: %d, Loaded: %d",
             chunksChecked, chunksInvalid, chunksTooFar, chunksLoaded);
  }
}

void ChunkManager::unloadDistantChunks(b2Vec2 cameraPos, float distance) {
  std::vector<ChunkCoord> chunksToUnload;

  for (const auto &[coord, chunk] : activeChunks) {
    b2Vec2 chunkWorldPos = chunk->getWorldPosition();
    float chunkSize = CHUNK_SIZE * Constants::TILE_SIZE.x;

    // Use same distance calculation as loading for consistency
    bool cameraInsideChunk = (cameraPos.x >= chunkWorldPos.x &&
                              cameraPos.x < chunkWorldPos.x + chunkSize &&
                              cameraPos.y >= chunkWorldPos.y &&
                              cameraPos.y < chunkWorldPos.y + chunkSize);

    float chunkDistance = 0.0f;
    if (cameraInsideChunk) {
      chunkDistance = 0.0f; // Never unload if camera is inside
    } else {
      float dx =
          std::max(0.0f, std::max(chunkWorldPos.x - cameraPos.x,
                                  cameraPos.x - (chunkWorldPos.x + chunkSize)));
      float dy =
          std::max(0.0f, std::max(chunkWorldPos.y - cameraPos.y,
                                  cameraPos.y - (chunkWorldPos.y + chunkSize)));
      chunkDistance = sqrt(dx * dx + dy * dy);
    }

    if (chunkDistance > distance) {
      chunksToUnload.push_back(coord);
    }
  }

  for (const ChunkCoord &coord : chunksToUnload) {
    activeChunks.erase(coord);
    TraceLog(LOG_DEBUG, "🧩 Unloaded chunk at (%d, %d)", coord.x, coord.y);
  }

  if (!chunksToUnload.empty()) {
    TraceLog(LOG_INFO, "🧹 Unloaded %zu distant chunks", chunksToUnload.size());
  }
}

void ChunkManager::cleanupOldChunks() {
  if (activeChunks.size() <= MAX_ACTIVE_CHUNKS * 0.8f)
    return; // Only cleanup when approaching memory limit

  std::vector<std::pair<ChunkCoord, double>> chunksByAge;
  double currentTime = GetTime();

  for (const auto &[coord, chunk] : activeChunks) {
    double age = currentTime - chunk->lastAccessTime;
    chunksByAge.push_back({coord, age});
  }

  // Sort by age (oldest first)
  std::sort(chunksByAge.begin(), chunksByAge.end(),
            [](const auto &a, const auto &b) { return a.second > b.second; });

  // Remove oldest chunks until we're below 80% capacity
  int chunksToRemove =
      activeChunks.size() - static_cast<int>(MAX_ACTIVE_CHUNKS * 0.8f);
  for (int i = 0; i < chunksToRemove && i < chunksByAge.size(); i++) {
    const ChunkCoord &coord = chunksByAge[i].first;
    activeChunks.erase(coord);
    TraceLog(LOG_DEBUG, "🧹 Cleaned up old chunk at (%d, %d)", coord.x,
             coord.y);
  }

  if (chunksToRemove > 0) {
    TraceLog(LOG_INFO, "🧹 Cleaned up %d old chunks", chunksToRemove);
  }
}

TileChunk *ChunkManager::getChunkAt(ChunkCoord coord) {
  auto it = activeChunks.find(coord);
  return (it != activeChunks.end()) ? it->second.get() : nullptr;
}

TileChunk *ChunkManager::getChunkAtWorldPosition(b2Vec2 worldPos) {
  ChunkCoord coord = worldToChunkCoord(worldPos);
  return getChunkAt(coord);
}

Tile *ChunkManager::getTileAtWorldPosition(b2Vec2 worldPos) {
  ChunkCoord chunkCoord = worldToChunkCoord(worldPos);
  TileChunk *chunk = getChunkAt(chunkCoord);

  if (!chunk)
    return nullptr;

  b2Vec2 localCoord = worldToLocalTileCoord(worldPos, chunkCoord);
  return chunk->getTileAt(static_cast<int>(localCoord.x),
                          static_cast<int>(localCoord.y));
}

Tile *ChunkManager::getTileAt(int gridX, int gridY) {
  ChunkCoord chunkCoord = {gridX / CHUNK_SIZE, gridY / CHUNK_SIZE};
  TileChunk *chunk = getChunkAt(chunkCoord);

  if (!chunk)
    return nullptr;

  int localX = gridX % CHUNK_SIZE;
  int localY = gridY % CHUNK_SIZE;
  return chunk->getTileAt(localX, localY);
}

ChunkCoord ChunkManager::worldToChunkCoord(b2Vec2 worldPos) const {
  // For infinite worlds, chunk coordinates are directly calculated from world
  // position
  int chunkX = static_cast<int>(
      floor(worldPos.x / (CHUNK_SIZE * Constants::TILE_SIZE.x)));
  int chunkY = static_cast<int>(
      floor(worldPos.y / (CHUNK_SIZE * Constants::TILE_SIZE.y)));

  static int callCount = 0;
  callCount++;
  if (callCount <= 3) {
    TraceLog(LOG_INFO, "🔍 worldToChunkCoord #%d:", callCount);
    TraceLog(LOG_INFO, "   Input world pos: (%.2f, %.2f)", worldPos.x,
             worldPos.y);
    TraceLog(LOG_INFO, "   Chunk size: %d, Tile size: (%.2f, %.2f)", CHUNK_SIZE,
             Constants::TILE_SIZE.x, Constants::TILE_SIZE.y);
    TraceLog(LOG_INFO, "   Calculation: %.2f / %.2f = %.2f", worldPos.x,
             (CHUNK_SIZE * Constants::TILE_SIZE.x),
             worldPos.x / (CHUNK_SIZE * Constants::TILE_SIZE.x));
    TraceLog(LOG_INFO, "   Result chunk: (%d, %d)", chunkX, chunkY);
  }

  return {chunkX, chunkY};
}

b2Vec2 ChunkManager::chunkCoordToWorld(ChunkCoord coord) const {
  // For infinite worlds, world position is directly calculated from chunk
  // coordinates
  return {coord.x * CHUNK_SIZE * Constants::TILE_SIZE.x,
          coord.y * CHUNK_SIZE * Constants::TILE_SIZE.y};
}

b2Vec2 ChunkManager::worldToLocalTileCoord(b2Vec2 worldPos,
                                           ChunkCoord chunkCoord) const {
  b2Vec2 chunkWorldPos = chunkCoordToWorld(chunkCoord);
  return {(worldPos.x - chunkWorldPos.x) / Constants::TILE_SIZE.x,
          (worldPos.y - chunkWorldPos.y) / Constants::TILE_SIZE.y};
}

bool ChunkManager::isValidChunkCoord(ChunkCoord coord) const {
  // For infinite worlds, all chunk coordinates are valid
  // We rely on memory management (MAX_ACTIVE_CHUNKS) to limit loaded chunks
  return true;
}

std::vector<Tile *> ChunkManager::getTilesInRadius(b2Vec2 centerPos,
                                                   float radius) {
  std::vector<Tile *> result;

  // Calculate chunk bounds that could contain tiles within radius
  ChunkCoord centerChunk = worldToChunkCoord(centerPos);
  int chunkRadius =
      static_cast<int>(ceil(radius / (CHUNK_SIZE * Constants::TILE_SIZE.x))) +
      1;

  TraceLog(LOG_DEBUG,
           "🔍 getTilesInRadius: Searching in %d chunk radius around (%d, %d)",
           chunkRadius, centerChunk.x, centerChunk.y);

  int chunksChecked = 0;
  int chunksWithTiles = 0;
  int tilesFound = 0;

  for (int dx = -chunkRadius; dx <= chunkRadius; dx++) {
    for (int dy = -chunkRadius; dy <= chunkRadius; dy++) {
      ChunkCoord chunkCoord = {centerChunk.x + dx, centerChunk.y + dy};
      chunksChecked++;

      TileChunk *chunk = getChunkAt(chunkCoord);
      if (!chunk) {
        TraceLog(LOG_DEBUG, "   Chunk (%d, %d) not loaded", chunkCoord.x,
                 chunkCoord.y);
        continue;
      }

      if (!chunk->isGenerated) {
        TraceLog(LOG_DEBUG, "   Chunk (%d, %d) not generated yet", chunkCoord.x,
                 chunkCoord.y);
        continue;
      }

      bool foundTilesInChunk = false;
      // Check each tile in chunk for distance
      for (int localX = 0; localX < CHUNK_SIZE; localX++) {
        for (int localY = 0; localY < CHUNK_SIZE; localY++) {
          Tile *tile = chunk->getTileAt(localX, localY);
          if (tile) {
            b2Vec2 tileCenter = tile->getCenter();
            float distance = sqrt(pow(tileCenter.x - centerPos.x, 2) +
                                  pow(tileCenter.y - centerPos.y, 2));
            if (distance <= radius) {
              result.push_back(tile);
              tilesFound++;
              foundTilesInChunk = true;
            }
          }
        }
      }

      if (foundTilesInChunk) {
        chunksWithTiles++;
      }
    }
  }

  TraceLog(LOG_DEBUG, "🔍 getTilesInRadius summary:");
  TraceLog(LOG_DEBUG, "   Chunks checked: %d", chunksChecked);
  TraceLog(LOG_DEBUG, "   Chunks with tiles: %d", chunksWithTiles);
  TraceLog(LOG_DEBUG, "   Total tiles found: %d", tilesFound);

  return result;
}

void ChunkManager::regenerateArea(b2Vec2 centerPos, float radius) {
  // Find all chunks that intersect with the regeneration area
  ChunkCoord centerChunk = worldToChunkCoord(centerPos);
  int chunkRadius =
      static_cast<int>(ceil(radius / (CHUNK_SIZE * Constants::TILE_SIZE.x))) +
      1;

  for (int dx = -chunkRadius; dx <= chunkRadius; dx++) {
    for (int dy = -chunkRadius; dy <= chunkRadius; dy++) {
      ChunkCoord chunkCoord = {centerChunk.x + dx, centerChunk.y + dy};
      TileChunk *chunk = getChunkAt(chunkCoord);

      if (chunk) {
        // Force regeneration of tiles and texture
        chunk->isGenerated = false;
        chunk->markTextureForUpdate();
        chunk->generateTiles(parentTileset);
      }
    }
  }
}

void ChunkManager::regenerateAllChunkTextures() {
  int regeneratedCount = 0;
  for (auto &[coord, chunk] : activeChunks) {
    if (chunk && chunk->isGenerated) {
      chunk->markTextureForUpdate();
      regeneratedCount++;
    }
  }
  TraceLog(LOG_INFO, "🎨 Marked %d chunk textures for regeneration",
           regeneratedCount);
}

void ChunkManager::clearAllChunkTextures() {
  int clearedCount = 0;
  for (auto &[coord, chunk] : activeChunks) {
    if (chunk && chunk->hasChunkTexture) {
      if (chunk->chunkTexture.id != 0) {
        UnloadTexture(chunk->chunkTexture);
        chunk->chunkTexture = {0};
      }
      chunk->hasChunkTexture = false;
      chunk->needsTextureUpdate = true;
      clearedCount++;
    }
  }
  TraceLog(LOG_INFO, "🧹 Cleared %d chunk textures from memory", clearedCount);
}

int ChunkManager::getChunkTextureMemoryUsage() const {
  // Must match TILE_TEXTURE_SIZE in generateChunkTexture()
  constexpr int TILE_TEXTURE_SIZE = 64;
  int totalMemory = 0;
  int textureCount = 0;

  for (const auto &[coord, chunk] : activeChunks) {
    if (chunk && chunk->hasChunkTexture && chunk->chunkTexture.id != 0) {
      // Calculate memory usage: width * height * 4 bytes per pixel (RGBA)
      int chunkPixelWidth = CHUNK_SIZE * TILE_TEXTURE_SIZE;
      int chunkPixelHeight = CHUNK_SIZE * TILE_TEXTURE_SIZE;
      totalMemory += chunkPixelWidth * chunkPixelHeight * 4;
      textureCount++;
    }
  }

  TraceLog(LOG_DEBUG, "🎨 Chunk texture memory: %d textures using ~%.2f MB",
           textureCount, totalMemory / (1024.0f * 1024.0f));

  return totalMemory;
}

// Physics management methods implementation
void ChunkManager::updateChunkPhysics(b2Vec2 cameraPos) {
  for (auto &[coord, chunk] : activeChunks) {
    if (chunk && chunk->isGenerated) {
      chunk->updatePhysicsBasedOnDistance(cameraPos);
    }
  }
}

void ChunkManager::loadPhysicsAroundPosition(b2Vec2 worldPos, float distance) {
  ChunkCoord centerChunk = worldToChunkCoord(worldPos);
  float chunkWorldSize = CHUNK_SIZE * Constants::TILE_SIZE.x;
  int chunkRadius = static_cast<int>(ceil(distance / chunkWorldSize)) + 1;

  for (int dx = -chunkRadius; dx <= chunkRadius; dx++) {
    for (int dy = -chunkRadius; dy <= chunkRadius; dy++) {
      ChunkCoord chunkCoord = {centerChunk.x + dx, centerChunk.y + dy};
      TileChunk *chunk = getChunkAt(chunkCoord);

      if (chunk && chunk->isGenerated && !chunk->hasPhysics) {
        chunk->generatePhysicsBodies();
      }
    }
  }
}

void ChunkManager::unloadDistantPhysics(b2Vec2 cameraPos, float distance) {
  for (auto &[coord, chunk] : activeChunks) {
    if (chunk && chunk->hasPhysics) {
      if (!chunk->shouldHavePhysics(cameraPos)) {
        chunk->destroyPhysicsBodies();
      }
    }
  }
}

void ChunkManager::regenerateAllPhysicsBodies() {
  int regeneratedCount = 0;
  for (auto &[coord, chunk] : activeChunks) {
    if (chunk && chunk->isGenerated) {
      chunk->destroyPhysicsBodies();
      chunk->generatePhysicsBodies();
      regeneratedCount++;
    }
  }
  TraceLog(LOG_INFO, "🔧 Regenerated physics bodies for %d chunks",
           regeneratedCount);
}

void ChunkManager::clearAllPhysicsBodies() {
  int clearedCount = 0;
  for (auto &[coord, chunk] : activeChunks) {
    if (chunk && chunk->hasPhysics) {
      chunk->destroyPhysicsBodies();
      clearedCount++;
    }
  }
  TraceLog(LOG_INFO, "🧹 Cleared physics bodies from %d chunks", clearedCount);
}

int ChunkManager::getActivePhysicsBodiesCount() const {
  int totalBodies = 0;
  for (const auto &[coord, chunk] : activeChunks) {
    if (chunk && chunk->hasPhysics) {
      if (chunk->useCompoundPhysics &&
          b2Body_IsValid(chunk->compoundPhysicsBodyId)) {
        totalBodies++; // Compound body counts as 1
      } else {
        totalBodies += chunk->individualPhysicsBodies.size();
      }
    }
  }
  return totalBodies;
}

void ChunkManager::logPerformanceStats() const {
  double avgRenderTime =
      renderCalls > 0 ? (totalRenderTime / renderCalls) * 1000.0 : 0.0;

  TraceLog(LOG_INFO, "🧩 CHUNK SYSTEM PERFORMANCE:");
  TraceLog(LOG_INFO, "   Active chunks: %d/%d (%.1f%% memory used)",
           getActiveChunkCount(), MAX_ACTIVE_CHUNKS,
           (float)getActiveChunkCount() / MAX_ACTIVE_CHUNKS * 100.0f);
  TraceLog(LOG_INFO, "   Loading chunks: %d", getLoadingChunkCount());
  TraceLog(LOG_INFO, "   Avg render time: %.3f ms per frame", avgRenderTime);
  TraceLog(LOG_INFO, "   Memory efficiency: %d chunks vs %d individual tiles",
           getActiveChunkCount(),
           getActiveChunkCount() * CHUNK_SIZE * CHUNK_SIZE);
  TraceLog(LOG_INFO,
           "   World: INFINITE - chunks loaded dynamically as needed");
}