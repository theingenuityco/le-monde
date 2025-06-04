#include "chunk_manager.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "texture_manager.hpp"
#include "tiles/tile_dirt.hpp"
#include "tiles/tile_water.hpp"
#include "tileset.hpp"
#include <algorithm>
#include <cmath>

// TileChunk Implementation
TileChunk::TileChunk(ChunkCoord coord, b2Vec2 worldPos)
    : coord(coord), worldPosition(worldPos), isGenerated(false), isDirty(true),
      lastAccessTime(GetTime()) {
  // Initialize tile grid
  tiles.resize(CHUNK_SIZE);
  for (int x = 0; x < CHUNK_SIZE; x++) {
    tiles[x].resize(CHUNK_SIZE);
  }
}

void TileChunk::generateTiles(Tileset *tileset) {
  if (isGenerated)
    return;

  for (int localX = 0; localX < CHUNK_SIZE; localX++) {
    for (int localY = 0; localY < CHUNK_SIZE; localY++) {
      // Calculate world grid position
      int worldGridX = coord.x * CHUNK_SIZE + localX;
      int worldGridY = coord.y * CHUNK_SIZE + localY;

      // Use tileset's tile initialization method for consistency
      tileset->initializeTile(worldGridX, worldGridY, tiles[localX][localY]);
    }
  }

  isGenerated = true;
  isDirty = true;
  lastAccessTime = GetTime();
}

void TileChunk::update() {
  if (!isGenerated)
    return;

  // Update all tiles in this chunk
  for (int x = 0; x < CHUNK_SIZE; x++) {
    for (int y = 0; y < CHUNK_SIZE; y++) {
      if (tiles[x][y]) {
        tiles[x][y]->update();
      }
    }
  }

  lastAccessTime = GetTime();
}

void TileChunk::render() {
  if (!isGenerated)
    return;

  // Group tiles by texture for batch rendering
  std::unordered_map<int, std::vector<Tile *>> tilesByTexture;

  int totalTiles = 0;
  for (int x = 0; x < CHUNK_SIZE; x++) {
    for (int y = 0; y < CHUNK_SIZE; y++) {
      if (tiles[x][y]) {
        int textureKey = tiles[x][y]->getTextureKey();
        tilesByTexture[textureKey].push_back(tiles[x][y].get());
        totalTiles++;
      }
    }
  }

  // Debug logging for first few renders
  static int renderCount = 0;
  renderCount++;
  if (renderCount <= 3) {
    TraceLog(LOG_INFO, "🎨 TileChunk::render #%d at (%d, %d):", renderCount,
             coord.x, coord.y);
    TraceLog(LOG_INFO, "   Total tiles: %d", totalTiles);
    TraceLog(LOG_INFO, "   Texture groups: %zu", tilesByTexture.size());
    if (totalTiles > 0) {
      // Log first tile position as example
      if (!tilesByTexture.empty() && !tilesByTexture.begin()->second.empty()) {
        Tile *firstTile = tilesByTexture.begin()->second[0];
        TraceLog(LOG_INFO, "   First tile world pos: (%.2f, %.2f)",
                 firstTile->worldPosition.x, firstTile->worldPosition.y);
      }
    }
  }

  // Render each texture batch
  auto &textureManager = TextureManager::getInstance();

  for (const auto &[textureKeyInt, tilesToRender] : tilesByTexture) {
    if (tilesToRender.empty())
      continue;

    TextureKey textureKey = static_cast<TextureKey>(textureKeyInt);
    Texture2D &texture = textureManager.getTexture(textureKey);

    Rectangle sourceRec = {0, 0, (float)texture.width, (float)texture.height};
    Vector2 origin = {0, 0};

    for (Tile *tile : tilesToRender) {
      // Convert world coordinates to screen coordinates for rendering
      Vector2 screenPos = Coordinate::WorldToScreen(tile->worldPosition);
      Vector2 screenSize = Coordinate::WorldToScreen(Constants::TILE_SIZE);

      Rectangle destRec = {screenPos.x, screenPos.y, screenSize.x,
                           screenSize.y};
      DrawTexturePro(texture, sourceRec, destRec, origin, 0.0f, WHITE);
    }
  }

  lastAccessTime = GetTime();
  isDirty = false;
}

Tile *TileChunk::getTileAt(int localX, int localY) {
  if (localX < 0 || localX >= CHUNK_SIZE || localY < 0 ||
      localY >= CHUNK_SIZE) {
    return nullptr;
  }

  if (!isGenerated)
    return nullptr;

  lastAccessTime = GetTime();
  return tiles[localX][localY].get();
}

b2Vec2 TileChunk::getWorldSize() const {
  return {CHUNK_SIZE * Constants::TILE_SIZE.x,
          CHUNK_SIZE * Constants::TILE_SIZE.y};
}

// ChunkManager Implementation
ChunkManager::ChunkManager(Tileset *tileset, b2Vec2 worldPos, b2Vec2 worldSz)
    : parentTileset(tileset), worldPosition(worldPos), worldSize(worldSz),
      framesSinceCleanup(0), totalRenderTime(0.0), renderCalls(0) {

  // Calculate world size in chunks
  worldChunksX = static_cast<int>(
      ceil(worldSize.x / (CHUNK_SIZE * Constants::TILE_SIZE.x)));
  worldChunksY = static_cast<int>(
      ceil(worldSize.y / (CHUNK_SIZE * Constants::TILE_SIZE.y)));

  TraceLog(LOG_INFO, "🧩 ChunkManager initialized:");
  TraceLog(LOG_INFO, "   Chunk size: %dx%d tiles", CHUNK_SIZE, CHUNK_SIZE);
  TraceLog(LOG_INFO, "   World chunks: %dx%d", worldChunksX, worldChunksY);
  TraceLog(LOG_INFO, "   Total possible chunks: %d",
           worldChunksX * worldChunksY);
  TraceLog(LOG_INFO, "   Max active chunks: %d", MAX_ACTIVE_CHUNKS);
}

void ChunkManager::update(b2Vec2 cameraPos, b2Vec2 viewSize, float zoom) {
  // Load chunks around camera position with reasonable limits
  float baseDistance =
      CHUNK_LOAD_DISTANCE * std::max(viewSize.x, viewSize.y) / zoom;

  // Clamp the load distance to prevent loading too many chunks - REDUCED for
  // performance
  float maxLoadDistance =
      800.0f; // REDUCED from 2000.0f - Maximum distance in world units
  float loadDistance = std::min(baseDistance, maxLoadDistance);

  static int updateCount = 0;
  updateCount++;
  if (updateCount <= 3) { // Log first 3 updates only
    TraceLog(LOG_INFO, "🧩 ChunkManager update #%d:", updateCount);
    TraceLog(LOG_INFO, "   Camera: (%.2f, %.2f)", cameraPos.x, cameraPos.y);
    TraceLog(LOG_INFO, "   View size: (%.2f, %.2f)", viewSize.x, viewSize.y);
    TraceLog(LOG_INFO, "   Zoom: %.4f", zoom);
    TraceLog(LOG_INFO, "   Base distance: %.2f, Clamped: %.2f", baseDistance,
             loadDistance);
  }

  loadChunksAroundPosition(cameraPos, loadDistance);

  // Update active chunks
  for (auto &[coord, chunk] : activeChunks) {
    chunk->update();
  }

  // Periodic cleanup
  framesSinceCleanup++;
  if (framesSinceCleanup >=
      180) { // REDUCED from 300 - Every 3 seconds at 60fps
    float unloadDistance = std::min(
        CHUNK_UNLOAD_DISTANCE * std::max(viewSize.x, viewSize.y) / zoom,
        maxLoadDistance *
            2.0f); // Unload distance should be larger than load distance
    unloadDistantChunks(cameraPos, unloadDistance);
    cleanupOldChunks();
    framesSinceCleanup = 0;
  }
}

void ChunkManager::render(b2Vec2 cameraPos, b2Vec2 viewSize, float zoom) {
  double renderStartTime = GetTime();
  int chunksRendered = 0;

  // Calculate visible chunk bounds
  ChunkCoord cameraChunk = worldToChunkCoord(cameraPos);
  int renderRadius =
      static_cast<int>(ceil(std::max(viewSize.x, viewSize.y) /
                            (CHUNK_SIZE * Constants::TILE_SIZE.x) / zoom)) +
      1;

  // Render chunks within view
  for (int dx = -renderRadius; dx <= renderRadius; dx++) {
    for (int dy = -renderRadius; dy <= renderRadius; dy++) {
      ChunkCoord chunkCoord = {cameraChunk.x + dx, cameraChunk.y + dy};

      if (!isValidChunkCoord(chunkCoord))
        continue;

      TileChunk *chunk = getChunkAt(chunkCoord);
      if (chunk && chunk->isGenerated) {
        chunk->render();
        chunksRendered++;
      }
    }
  }

  // Performance tracking
  double renderEndTime = GetTime();
  totalRenderTime += (renderEndTime - renderStartTime);
  renderCalls++;

  // Log performance stats periodically
  static int logCounter = 0;
  logCounter++;
  if (logCounter % 180 == 0) { // REDUCED from 300 - Every 3 seconds
    logPerformanceStats();
    totalRenderTime = 0.0;
    renderCalls = 0;
  }
}

void ChunkManager::loadChunksAroundPosition(b2Vec2 worldPos, float distance) {
  ChunkCoord centerChunk = worldToChunkCoord(worldPos);
  int chunkRadius =
      static_cast<int>(ceil(distance / (CHUNK_SIZE * Constants::TILE_SIZE.x))) +
      1;

  static int loadCallCount = 0;
  loadCallCount++;
  if (loadCallCount == 1) { // Only log first call
    TraceLog(LOG_INFO, "🧩 Loading chunks around position (%.2f, %.2f)",
             worldPos.x, worldPos.y);
    TraceLog(LOG_INFO, "   Center chunk: (%d, %d)", centerChunk.x,
             centerChunk.y);
    TraceLog(LOG_INFO, "   Distance: %.2f, Radius: %d chunks", distance,
             chunkRadius);
    TraceLog(LOG_INFO, "   Active chunks: %zu/%d", activeChunks.size(),
             MAX_ACTIVE_CHUNKS);
    TraceLog(LOG_INFO, "   World chunks: %dx%d", worldChunksX, worldChunksY);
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

      // Check if chunk is within distance
      b2Vec2 chunkWorldPos = chunkCoordToWorld(chunkCoord);
      float chunkDistance = sqrt(pow(chunkWorldPos.x - worldPos.x, 2) +
                                 pow(chunkWorldPos.y - worldPos.y, 2));

      if (chunkDistance <= distance) {
        // Load chunk if not already active and not at memory limit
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
    float chunkDistance = sqrt(pow(chunkWorldPos.x - cameraPos.x, 2) +
                               pow(chunkWorldPos.y - cameraPos.y, 2));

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
    return; // Only cleanup when near limit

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
  int chunkX = static_cast<int>(floor((worldPos.x - worldPosition.x) /
                                      (CHUNK_SIZE * Constants::TILE_SIZE.x)));
  int chunkY = static_cast<int>(floor((worldPos.y - worldPosition.y) /
                                      (CHUNK_SIZE * Constants::TILE_SIZE.y)));

  // Debug logging for first few calls
  static int callCount = 0;
  callCount++;
  if (callCount <= 3) {
    TraceLog(LOG_INFO, "🔍 worldToChunkCoord #%d:", callCount);
    TraceLog(LOG_INFO, "   Input world pos: (%.2f, %.2f)", worldPos.x,
             worldPos.y);
    TraceLog(LOG_INFO, "   World position: (%.2f, %.2f)", worldPosition.x,
             worldPosition.y);
    TraceLog(LOG_INFO, "   Chunk size: %d, Tile size: (%.2f, %.2f)", CHUNK_SIZE,
             Constants::TILE_SIZE.x, Constants::TILE_SIZE.y);
    TraceLog(LOG_INFO, "   Calculation: (%.2f - %.2f) / %.2f = %.2f",
             worldPos.x, worldPosition.x, (CHUNK_SIZE * Constants::TILE_SIZE.x),
             (worldPos.x - worldPosition.x) /
                 (CHUNK_SIZE * Constants::TILE_SIZE.x));
    TraceLog(LOG_INFO, "   Result chunk: (%d, %d)", chunkX, chunkY);
  }

  return {chunkX, chunkY};
}

b2Vec2 ChunkManager::chunkCoordToWorld(ChunkCoord coord) const {
  return {worldPosition.x + coord.x * CHUNK_SIZE * Constants::TILE_SIZE.x,
          worldPosition.y + coord.y * CHUNK_SIZE * Constants::TILE_SIZE.y};
}

b2Vec2 ChunkManager::worldToLocalTileCoord(b2Vec2 worldPos,
                                           ChunkCoord chunkCoord) const {
  b2Vec2 chunkWorldPos = chunkCoordToWorld(chunkCoord);
  return {(worldPos.x - chunkWorldPos.x) / Constants::TILE_SIZE.x,
          (worldPos.y - chunkWorldPos.y) / Constants::TILE_SIZE.y};
}

bool ChunkManager::isValidChunkCoord(ChunkCoord coord) const {
  return coord.x >= 0 && coord.x < worldChunksX && coord.y >= 0 &&
         coord.y < worldChunksY;
}

std::vector<Tile *> ChunkManager::getTilesInRadius(b2Vec2 centerPos,
                                                   float radius) {
  std::vector<Tile *> result;

  // Calculate chunk bounds for the radius
  ChunkCoord centerChunk = worldToChunkCoord(centerPos);
  int chunkRadius =
      static_cast<int>(ceil(radius / (CHUNK_SIZE * Constants::TILE_SIZE.x))) +
      1;

  for (int dx = -chunkRadius; dx <= chunkRadius; dx++) {
    for (int dy = -chunkRadius; dy <= chunkRadius; dy++) {
      ChunkCoord chunkCoord = {centerChunk.x + dx, centerChunk.y + dy};
      TileChunk *chunk = getChunkAt(chunkCoord);

      if (!chunk || !chunk->isGenerated)
        continue;

      // Check tiles in this chunk
      for (int localX = 0; localX < CHUNK_SIZE; localX++) {
        for (int localY = 0; localY < CHUNK_SIZE; localY++) {
          Tile *tile = chunk->getTileAt(localX, localY);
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
    }
  }

  return result;
}

void ChunkManager::regenerateArea(b2Vec2 centerPos, float radius) {
  // Get affected chunks
  ChunkCoord centerChunk = worldToChunkCoord(centerPos);
  int chunkRadius =
      static_cast<int>(ceil(radius / (CHUNK_SIZE * Constants::TILE_SIZE.x))) +
      1;

  for (int dx = -chunkRadius; dx <= chunkRadius; dx++) {
    for (int dy = -chunkRadius; dy <= chunkRadius; dy++) {
      ChunkCoord chunkCoord = {centerChunk.x + dx, centerChunk.y + dy};
      TileChunk *chunk = getChunkAt(chunkCoord);

      if (chunk) {
        // Mark as not generated to force regeneration
        chunk->isGenerated = false;
        chunk->generateTiles(parentTileset);
      }
    }
  }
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
  TraceLog(LOG_INFO, "   Chunk utilization: ~%.1f%% tiles loaded vs full world",
           (float)(getActiveChunkCount() * CHUNK_SIZE * CHUNK_SIZE) /
               (worldChunksX * worldChunksY * CHUNK_SIZE * CHUNK_SIZE) *
               100.0f);
}