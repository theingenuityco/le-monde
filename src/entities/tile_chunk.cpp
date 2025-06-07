#include "tile_chunk.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp"
#include "texture_manager.hpp"
#include "tiles/tile_dirt.hpp"
#include "tiles/tile_water.hpp"
#include "tileset.hpp"
#include <algorithm>
#include <cmath>
#include <unordered_map>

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
  // Clean up physics bodies before cleaning up texture
  destroyPhysicsBodies();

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
          tileColor = Constants::TILE_DIRT_COLOR;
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

  // Add a small overlap (0.5 pixels) to prevent gaps
  screenSize.x += 1.0f;
  screenSize.y += 1.0f;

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

  // Handle physics updates if needed
  if (needsPhysicsUpdate) {
    destroyPhysicsBodies();
    generatePhysicsBodies();
    needsPhysicsUpdate = false;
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

// Physics management methods implementation
void TileChunk::generatePhysicsBodies() {
  if (!ENABLE_CHUNK_PHYSICS || !isGenerated || hasPhysics) {
    static int skipCount = 0;
    skipCount++;
    if (skipCount <= 2) {
      TraceLog(LOG_DEBUG,
               "🔧 Skip physics generation for chunk (%d, %d): enabled=%d, "
               "generated=%d, hasPhysics=%d",
               coord.x, coord.y, ENABLE_CHUNK_PHYSICS, isGenerated, hasPhysics);
    }
    return;
  }

  static int startCount = 0;
  startCount++;
  if (startCount <= 2) {
    TraceLog(LOG_INFO, "🔧 Starting physics generation for chunk (%d, %d)",
             coord.x, coord.y);
  }

  if (USE_COMPOUND_PHYSICS_BODIES && useCompoundPhysics) {
    generateCompoundPhysicsBody();
  } else {
    generateIndividualPhysicsBodies();
  }
}

void TileChunk::destroyPhysicsBodies() {
  if (!hasPhysics) {
    return;
  }

  // Destroy compound body if exists
  if (b2Body_IsValid(compoundPhysicsBodyId)) {
    b2DestroyBody(compoundPhysicsBodyId);
    compoundPhysicsBodyId = b2_nullBodyId;
  }

  // Destroy individual bodies if they exist
  for (b2BodyId bodyId : individualPhysicsBodies) {
    if (b2Body_IsValid(bodyId)) {
      b2DestroyBody(bodyId);
    }
  }
  individualPhysicsBodies.clear();

  hasPhysics = false;
}

void TileChunk::generateCompoundPhysicsBody() {
  auto &game = Game::getInstance();
  if (!b2World_IsValid(game.physicsWorldId)) {
    hasPhysics = true; // Mark as processed even if world is invalid
    TraceLog(LOG_WARNING, "🔧 Physics world invalid for chunk (%d, %d)",
             coord.x, coord.y);
    return;
  }

  // Count dirt tiles first
  std::vector<std::pair<int, int>> dirtTilePositions;
  for (int x = 0; x < CHUNK_SIZE; x++) {
    for (int y = 0; y < CHUNK_SIZE; y++) {
      if (tiles[x][y] && tiles[x][y]->shouldHavePhysics()) {
        dirtTilePositions.push_back({x, y});
      }
    }
  }

  if (dirtTilePositions.empty()) {
    hasPhysics = true; // Mark as processed even if no physics tiles
    TraceLog(LOG_DEBUG, "🔧 No physics tiles in chunk (%d, %d)", coord.x,
             coord.y);
    return;
  }

  // For performance, use individual static bodies positioned correctly
  b2ShapeDef shapeDef = b2DefaultShapeDef();
  shapeDef.density = 1.0f;
  shapeDef.material.friction = 0.7f;    // Dirt-like friction
  shapeDef.material.restitution = 0.1f; // Low bounce

  for (const auto &[localX, localY] : dirtTilePositions) {
    Tile *tile = tiles[localX][localY].get();
    if (!tile || !tile->shouldHavePhysics()) {
      continue; // Skip if tile is invalid or shouldn't have physics
    }

    // Create individual static body for this tile using helper methods
    b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_staticBody;
    bodyDef.position = tile->getPhysicsCenter();
    b2BodyId tileBodyId = b2CreateBody(game.physicsWorldId, &bodyDef);

    // Create box shape using helper method
    b2Vec2 halfSize = tile->getPhysicsHalfSize();
    b2Polygon box = b2MakeBox(halfSize.x, halfSize.y);
    b2CreatePolygonShape(tileBodyId, &shapeDef, &box);

    // Store the body ID
    individualPhysicsBodies.push_back(tileBodyId);

    // Validate the physics body position matches our expectation
    b2Vec2 actualPosition = b2Body_GetPosition(tileBodyId);
    b2Vec2 expectedCenter = tile->getPhysicsCenter();
    float deltaX = abs(expectedCenter.x - actualPosition.x);
    float deltaY = abs(expectedCenter.y - actualPosition.y);
    const float RELATIVE_TOLERANCE = Constants::TILE_SIZE.x * 0.0001f;

    if (deltaX > RELATIVE_TOLERANCE || deltaY > RELATIVE_TOLERANCE) {
      TraceLog(LOG_WARNING, "⚠️  Chunk physics body misalignment!");
      TraceLog(LOG_WARNING,
               "   Tile [%d,%d] expected: (%.3f, %.3f), actual: (%.3f, %.3f)",
               localX, localY, expectedCenter.x, expectedCenter.y,
               actualPosition.x, actualPosition.y);
    }
  }

  hasPhysics = true;

  TraceLog(LOG_INFO,
           "🔧 Generated %zu physics bodies for dirt tiles in chunk (%d, %d)",
           dirtTilePositions.size(), coord.x, coord.y);

  // Debug: Log first few physics body positions for alignment verification
  static int debugChunkCount = 0;
  debugChunkCount++;
  if (debugChunkCount <= 2 && !dirtTilePositions.empty()) {
    TraceLog(LOG_INFO,
             "🔧 Physics body alignment check for chunk (%d, %d):", coord.x,
             coord.y);
    for (size_t i = 0; i < std::min(size_t(3), dirtTilePositions.size()); i++) {
      const auto &[localX, localY] = dirtTilePositions[i];
      Tile *tile = tiles[localX][localY].get();
      if (tile) {
        b2Vec2 physicsCenter = tile->getPhysicsCenter();
        TraceLog(
            LOG_INFO,
            "   Tile [%d,%d]: worldPos=(%.2f,%.2f), physicsCenter=(%.2f,%.2f)",
            localX, localY, tile->worldPosition.x, tile->worldPosition.y,
            physicsCenter.x, physicsCenter.y);
      }
    }
  }
}

void TileChunk::generateIndividualPhysicsBodies() {
  auto &game = Game::getInstance();
  if (!b2World_IsValid(game.physicsWorldId)) {
    hasPhysics = true; // Mark as processed even if world is invalid
    TraceLog(LOG_WARNING,
             "🔧 Physics world invalid for individual bodies in chunk (%d, %d)",
             coord.x, coord.y);
    return;
  }

  int bodiesCreated = 0;

  for (int x = 0; x < CHUNK_SIZE; x++) {
    for (int y = 0; y < CHUNK_SIZE; y++) {
      if (tiles[x][y] && tiles[x][y]->shouldHavePhysics()) {
        // Let the tile create its own physics body
        tiles[x][y]->createPhysicsBody();

        if (tiles[x][y]->isPhysicsBodyValid()) {
          individualPhysicsBodies.push_back(tiles[x][y]->physicsBodyId);
          bodiesCreated++;
        }

        // Limit the number of individual bodies for performance
        if (bodiesCreated >= MAX_PHYSICS_BODIES_PER_CHUNK) {
          break;
        }
      }
    }

    if (bodiesCreated >= MAX_PHYSICS_BODIES_PER_CHUNK) {
      break;
    }
  }

  // Always mark as processed, regardless of whether bodies were created
  hasPhysics = true;

  if (bodiesCreated > 0) {
    TraceLog(LOG_INFO,
             "🔧 Generated %d individual physics bodies for chunk (%d, %d)",
             bodiesCreated, coord.x, coord.y);
  } else {
    TraceLog(LOG_DEBUG,
             "🔧 No individual physics bodies created for chunk (%d, %d)",
             coord.x, coord.y);
  }
}

void TileChunk::updatePhysicsBasedOnDistance(b2Vec2 cameraPos) {
  bool shouldLoad = shouldHavePhysics(cameraPos);

  // Calculate distance for debugging
  b2Vec2 chunkCenter = {
      worldPosition.x + (CHUNK_SIZE * Constants::TILE_SIZE.x) * 0.5f,
      worldPosition.y + (CHUNK_SIZE * Constants::TILE_SIZE.y) * 0.5f};
  float distance = sqrt(pow(chunkCenter.x - cameraPos.x, 2) +
                        pow(chunkCenter.y - cameraPos.y, 2));

  static int debugCount = 0;
  debugCount++;
  if (debugCount <= 2) {
    TraceLog(LOG_INFO,
             "🔧 Physics update chunk (%d, %d): camera=(%.1f,%.1f), "
             "center=(%.1f,%.1f), distance=%.1f, threshold=%.1f, "
             "shouldLoad=%d, hasPhysics=%d",
             coord.x, coord.y, cameraPos.x, cameraPos.y, chunkCenter.x,
             chunkCenter.y, distance, physicsLoadDistance, shouldLoad,
             hasPhysics);
  }

  if (shouldLoad && !hasPhysics && ENABLE_CHUNK_PHYSICS) {
    generatePhysicsBodies();
  } else if (!shouldLoad && hasPhysics) {
    destroyPhysicsBodies();
  }
}

bool TileChunk::shouldHavePhysics(b2Vec2 cameraPos) const {
  // Calculate distance from camera to chunk
  b2Vec2 chunkCenter = {
      worldPosition.x + (CHUNK_SIZE * Constants::TILE_SIZE.x) * 0.5f,
      worldPosition.y + (CHUNK_SIZE * Constants::TILE_SIZE.y) * 0.5f};

  float distance = sqrt(pow(chunkCenter.x - cameraPos.x, 2) +
                        pow(chunkCenter.y - cameraPos.y, 2));

  return distance <= physicsLoadDistance;
}