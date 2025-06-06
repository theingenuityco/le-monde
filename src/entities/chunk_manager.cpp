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
      lastAccessTime(GetTime()), chunkTexture({0}), hasChunkTexture(false),
      needsTextureUpdate(true) {
  // Initialize tile grid
  tiles.resize(CHUNK_SIZE);
  for (int x = 0; x < CHUNK_SIZE; x++) {
    tiles[x].resize(CHUNK_SIZE);
  }
}

TileChunk::~TileChunk() {
  if (hasChunkTexture && chunkTexture.id != 0) {
    UnloadTexture(chunkTexture);
  }
}

void TileChunk::generateTiles(Tileset *tileset) {
  if (isGenerated)
    return;

  // Generate tiles using tileset's world grid coordinates
  for (int localX = 0; localX < CHUNK_SIZE; localX++) {
    for (int localY = 0; localY < CHUNK_SIZE; localY++) {
      int worldGridX = coord.x * CHUNK_SIZE + localX;
      int worldGridY = coord.y * CHUNK_SIZE + localY;

      tileset->initializeTile(worldGridX, worldGridY, tiles[localX][localY]);
    }
  }

  isGenerated = true;
  isDirty = true;
  needsTextureUpdate = true;
  lastAccessTime = GetTime();
}

void TileChunk::generateChunkTexture() {
  if (!isGenerated || !needsTextureUpdate) {
    return;
  }

  // Use fixed pixel size per tile for chunk texture optimization
  constexpr int TILE_TEXTURE_SIZE = 64;
  int chunkPixelWidth = CHUNK_SIZE * TILE_TEXTURE_SIZE;
  int chunkPixelHeight = CHUNK_SIZE * TILE_TEXTURE_SIZE;

  TraceLog(LOG_INFO, "🎨 Creating chunk texture (%d, %d) - %dx%d pixels",
           coord.x, coord.y, chunkPixelWidth, chunkPixelHeight);

  Image chunkImage = GenImageColor(chunkPixelWidth, chunkPixelHeight, BLANK);

  int tilesDrawn = 0;

  // Render all tiles to the chunk texture
  for (int x = 0; x < CHUNK_SIZE; x++) {
    for (int y = 0; y < CHUNK_SIZE; y++) {
      if (tiles[x][y]) {
        Color tileColor;

        // Determine tile color based on type (skip water tiles for performance)
        if (auto dirtTile = dynamic_cast<TileDirt *>(tiles[x][y].get())) {
          tileColor = {139, 69, 19, 255};
        } else if (auto waterTile =
                       dynamic_cast<TileWater *>(tiles[x][y].get())) {
          continue; // Skip water tiles
        } else {
          continue;
        }

        Rectangle tileRect = {
            (float)(x * TILE_TEXTURE_SIZE), (float)(y * TILE_TEXTURE_SIZE),
            (float)TILE_TEXTURE_SIZE, (float)TILE_TEXTURE_SIZE};

        ImageDrawRectangleRec(&chunkImage, tileRect, tileColor);
        tilesDrawn++;
      }
    }
  }

  // Replace old texture
  if (hasChunkTexture && chunkTexture.id != 0) {
    UnloadTexture(chunkTexture);
  }

  chunkTexture = LoadTextureFromImage(chunkImage);
  UnloadImage(chunkImage);

  hasChunkTexture = true;
  needsTextureUpdate = false;

  TraceLog(LOG_INFO,
           "🎨 Generated chunk texture for chunk (%d, %d) - %dx%d pixels, %d "
           "tiles drawn (~%.2f MB)",
           coord.x, coord.y, chunkPixelWidth, chunkPixelHeight, tilesDrawn,
           (chunkPixelWidth * chunkPixelHeight * 4) / (1024.0f * 1024.0f));
}

void TileChunk::renderOptimized() {
  if (!isGenerated) {
    return;
  }

  // Generate chunk texture if needed
  if (!hasChunkTexture || needsTextureUpdate) {
    generateChunkTexture();
  }

  if (!hasChunkTexture || chunkTexture.id == 0) {
    // Fallback to individual tile rendering
    TraceLog(LOG_WARNING,
             "🎨 Chunk texture failed for (%d, %d), using fallback rendering",
             coord.x, coord.y);
    render();
    return;
  }

  // Draw single chunk texture (1 draw call vs 256+ individual tiles)
  Vector2 screenPos = Coordinate::WorldToScreen(worldPosition);
  Vector2 screenSize = {
      CHUNK_SIZE * Coordinate::WorldToScreen(Constants::TILE_SIZE).x,
      CHUNK_SIZE * Coordinate::WorldToScreen(Constants::TILE_SIZE).y};

  Rectangle sourceRec = {0, 0, (float)chunkTexture.width,
                         (float)chunkTexture.height};
  Rectangle destRec = {screenPos.x, screenPos.y, screenSize.x, screenSize.y};
  Vector2 origin = {0, 0};

  DrawTexturePro(chunkTexture, sourceRec, destRec, origin, 0.0f, WHITE);

  lastAccessTime = GetTime();
  isDirty = false;
}

void TileChunk::markTextureForUpdate() { needsTextureUpdate = true; }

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

  // Group tiles by texture for batched rendering
  std::unordered_map<std::string, std::vector<Tile *>> tilesByTexture;

  int totalTiles = 0;
  for (int x = 0; x < CHUNK_SIZE; x++) {
    for (int y = 0; y < CHUNK_SIZE; y++) {
      if (tiles[x][y]) {
        std::string textureKey;

        // Determine texture key (skip water tiles for performance)
        if (auto dirtTile = dynamic_cast<TileDirt *>(tiles[x][y].get())) {
          textureKey = TileDirt::TEXTURE_KEY;
        } else if (auto waterTile =
                       dynamic_cast<TileWater *>(tiles[x][y].get())) {
          continue; // Skip water tiles
        } else {
          continue;
        }

        tilesByTexture[textureKey].push_back(tiles[x][y].get());
        totalTiles++;
      }
    }
  }

  // Debug logging for initial renders
  static int renderCount = 0;
  renderCount++;
  if (renderCount <= 3) {
    TraceLog(LOG_INFO, "🎨 TileChunk::render #%d at (%d, %d):", renderCount,
             coord.x, coord.y);
    TraceLog(LOG_INFO, "   Total tiles: %d", totalTiles);
    TraceLog(LOG_INFO, "   Texture groups: %zu", tilesByTexture.size());
    if (totalTiles > 0) {
      if (!tilesByTexture.empty() && !tilesByTexture.begin()->second.empty()) {
        Tile *firstTile = tilesByTexture.begin()->second[0];
        TraceLog(LOG_INFO, "   First tile world pos: (%.2f, %.2f)",
                 firstTile->worldPosition.x, firstTile->worldPosition.y);
      }
    }
  }

  // Render tiles grouped by texture
  auto &textureManager = TextureManager::getInstance();

  for (const auto &[textureKey, tilesToRender] : tilesByTexture) {
    if (tilesToRender.empty())
      continue;

    Texture2D &texture = textureManager.getTexture(textureKey);

    Rectangle sourceRec = {0, 0, (float)texture.width, (float)texture.height};
    Vector2 origin = {0, 0};

    for (Tile *tile : tilesToRender) {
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
      lastCameraPos(worldPos), cameraVelocity({0, 0}),
      hasPreviousCameraPos(false), framesSinceCleanup(0), totalRenderTime(0.0),
      renderCalls(0) {

  // Calculate world boundaries in chunk coordinates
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
  float loadDistance = std::min(baseDistance, maxLoadDistance);

  static int updateCount = 0;
  updateCount++;
  if (updateCount <= 3) {
    TraceLog(LOG_INFO, "🧩 ChunkManager update #%d:", updateCount);
    TraceLog(LOG_INFO, "   Camera: (%.2f, %.2f)", cameraPos.x, cameraPos.y);
    TraceLog(LOG_INFO, "   View size: (%.2f, %.2f)", viewSize.x, viewSize.y);
    TraceLog(LOG_INFO, "   Zoom: %.4f", zoom);
    TraceLog(LOG_INFO, "   Base distance: %.2f, Clamped: %.2f", baseDistance,
             loadDistance);
    if (hasPreviousCameraPos) {
      TraceLog(LOG_INFO, "   Camera velocity: (%.2f, %.2f)", cameraVelocity.x,
               cameraVelocity.y);
    }
  }

  // Load chunks around current camera position
  loadChunksAroundPosition(cameraPos, loadDistance);

  // Predictive loading: load chunks ahead of camera movement
  float movementMagnitude = sqrt(cameraVelocity.x * cameraVelocity.x +
                                 cameraVelocity.y * cameraVelocity.y);
  if (movementMagnitude > 1.0f) {
    // Predict where camera will be in a few frames
    float predictionMultiplier = 3.0f;
    b2Vec2 predictedPos = {
        cameraPos.x + cameraVelocity.x * predictionMultiplier,
        cameraPos.y + cameraVelocity.y * predictionMultiplier};

    float predictiveDistance = loadDistance * 0.5f;
    loadChunksAroundPosition(predictedPos, predictiveDistance);

    if (updateCount <= 3) {
      TraceLog(LOG_INFO,
               "   Predictive loading at: (%.2f, %.2f), distance: %.2f",
               predictedPos.x, predictedPos.y, predictiveDistance);
    }
  }

  // Update all active chunks
  for (auto &[coord, chunk] : activeChunks) {
    chunk->update();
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
  int chunkX = static_cast<int>(floor((worldPos.x - worldPosition.x) /
                                      (CHUNK_SIZE * Constants::TILE_SIZE.x)));
  int chunkY = static_cast<int>(floor((worldPos.y - worldPosition.y) /
                                      (CHUNK_SIZE * Constants::TILE_SIZE.y)));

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

  // Calculate chunk bounds that could contain tiles within radius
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
            }
          }
        }
      }
    }
  }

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