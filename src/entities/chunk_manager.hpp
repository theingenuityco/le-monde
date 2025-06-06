#pragma once

/*
 * ===============================================================================
 *                           CHUNK TEXTURE SYSTEM EXPLAINED
 * ===============================================================================
 *
 * This system optimizes tile rendering by combining multiple tiles into single
 * chunk textures, dramatically reducing draw calls from thousands to dozens.
 *
 * WORLD COORDINATE SYSTEM:
 * ========================
 * - World uses Box2D physics units (meters)
 * - PPM (Pixels Per Meter) = 100.0 converts world units to screen pixels
 * - TILE_SIZE = 16.0 × 16.0 world units (meters)
 * - Each tile = 16 × 100 = 1600 × 1600 screen pixels (at 1:1 zoom)
 *
 * CHUNK ORGANIZATION:
 * ===================
 *
 * World Layout (top view):
 * ┌─────────────────────────────────────────────────────────────┐
 * │ WORLD_SIZE = 4000×4000 world units                          │
 * │ ┌─────────────┬─────────────┬─────────────┬─────────────┐   │
 * │ │ Chunk(0,0)  │ Chunk(1,0)  │ Chunk(2,0)  │ Chunk(3,0)  │   │
 * │ │ 16×16 tiles │ 16×16 tiles │ 16×16 tiles │ 16×16 tiles │   │
 * │ ├─────────────┼─────────────┼─────────────┼─────────────┤   │
 * │ │ Chunk(0,1)  │ Chunk(1,1)  │ Chunk(2,1)  │ Chunk(3,1)  │   │
 * │ │ 16×16 tiles │ 16×16 tiles │ 16×16 tiles │ 16×16 tiles │   │
 * │ └─────────────┴─────────────┴─────────────┴─────────────┘   │
 * │ Total: 15×15 = 225 chunks possible                          │
 * │ Each chunk = 256×256 world units (16 tiles × 16 units)     │
 * └─────────────────────────────────────────────────────────────┘
 *
 * INDIVIDUAL CHUNK DETAIL:
 * ========================
 *
 * Single Chunk (16×16 tiles):
 * ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐  ← Each cell = 1 tile
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤    (16×16 world units)
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤  World Size per Chunk:
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤  256×256 world units
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤  (16 tiles × 16 units/tile)
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤  Screen Size per Chunk:
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤  25,600×25,600 pixels
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤  (256 × 100 PPM)
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤  Chunk Texture Size:
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤  1,024×1,024 pixels
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤  (16 tiles × 64 pixels/tile)
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤
 * ├─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┼─┤
 * └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘
 *
 * TEXTURE OPTIMIZATION COMPARISON:
 * ================================
 *
 * WITHOUT Optimization (original rendering):
 * ┌──────────────────────────────────────────────────────────────┐
 * │ Per Frame: Up to 256 individual tile draw calls per chunk   │
 * │ GPU State Changes: 256 texture binds + 256 draw calls       │
 * │ Memory: Individual tile textures loaded separately          │
 * │ Performance: Poor (many draw calls = GPU bottleneck)        │
 * └──────────────────────────────────────────────────────────────┘
 *
 * WITH Optimization (chunk texture rendering):
 * ┌──────────────────────────────────────────────────────────────┐
 * │ Per Frame: 1 single draw call per chunk                     │
 * │ GPU State Changes: 1 texture bind + 1 draw call             │
 * │ Memory: Combined chunk texture (1024×1024 pixels = 4MB)     │
 * │ Performance: Excellent (1 draw call vs 256)                 │
 * └──────────────────────────────────────────────────────────────┘
 *
 * CURRENT CONFIGURATION VALUES:
 * =============================
 *
 * Core Settings:
 * - CHUNK_SIZE = 128                    // 128×128 tiles per chunk
 * - TILE_TEXTURE_SIZE = 64             // 64×64 pixels per tile in chunk
 * texture
 * - MAX_ACTIVE_CHUNKS = 64             // INCREASED from 32 to 64 for better
 * coverage during camera movement
 * - USE_CHUNK_TEXTURE_OPTIMIZATION = true
 *
 * World Settings (from constants.hpp):
 * - TILE_SIZE = 16.0×16.0              // World units per tile
 * - PPM = 100.0                        // Screen pixels per world unit
 *
 * Calculated Sizes:
 * - Chunk World Size = 256×256 units   // 16 tiles × 16 units/tile
 * - Chunk Screen Size = 25,600×25,600 pixels  // 256 units × 100 PPM
 * - Chunk Texture Size = 1,024×1,024 pixels   // 16 tiles × 64 pixels/tile
 * - Memory per Chunk = 4 MB            // 1024×1024×4 bytes (RGBA)
 * - Total Memory = 128 MB              // 32 chunks × 4 MB/chunk
 *
 * PERFORMANCE GAINS:
 * ==================
 *
 * Draw Call Reduction:
 * • Old System: 32 chunks × 256 tiles = 8,192 draw calls per frame
 * • New System: 32 chunks × 1 texture = 32 draw calls per frame
 * • Performance Gain: 256× fewer draw calls!
 *
 * Memory Trade-off:
 * • We use more VRAM (128 MB for chunk textures)
 * • But gain massive CPU/GPU performance from fewer draw calls
 * • Modern GPUs handle large textures efficiently
 *
 * SCALING CONSIDERATIONS:
 * =======================
 *
 * To Increase Quality (more pixels per tile):
 * - Increase TILE_TEXTURE_SIZE (64 → 128 → 256)
 * - Memory usage scales quadratically: 4MB → 16MB → 64MB per chunk
 *
 * To Reduce Memory Usage:
 * - Decrease MAX_ACTIVE_CHUNKS (32 → 16 → 8)
 * - Decrease TILE_TEXTURE_SIZE (64 → 32 → 16)
 * - Decrease CHUNK_SIZE (16 → 8 → 4)
 *
 * To Improve Loading Performance:
 * - Decrease CHUNK_LOAD_DISTANCE (load fewer chunks)
 * - Increase CHUNK_UNLOAD_DISTANCE (unload sooner)
 *
 * ===============================================================================
 */

#include "box2d/box2d.h"
#include "raylib.h"
#include "tiles/tile.hpp"
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// Forward declarations
class Tileset;

// Chunk configuration
constexpr int CHUNK_SIZE = 128;
constexpr int MAX_ACTIVE_CHUNKS = 512;
constexpr float CHUNK_LOAD_DISTANCE = 2.0f;
constexpr float CHUNK_UNLOAD_DISTANCE = 2.0f;
constexpr bool USE_CHUNK_TEXTURE_OPTIMIZATION = true;

struct ChunkCoord {
  int x, y;

  ChunkCoord(int x = 0, int y = 0) : x(x), y(y) {}

  bool operator==(const ChunkCoord &other) const {
    return x == other.x && y == other.y;
  }

  struct Hash {
    std::size_t operator()(const ChunkCoord &coord) const {
      return std::hash<int>()(coord.x) ^ (std::hash<int>()(coord.y) << 1);
    }
  };

  float distanceTo(const ChunkCoord &other) const {
    return sqrt(pow(x - other.x, 2) + pow(y - other.y, 2));
  }
};

struct TileChunk {
  ChunkCoord coord;
  b2Vec2 worldPosition;
  std::vector<std::vector<std::unique_ptr<Tile>>> tiles;
  bool isGenerated;
  bool isDirty;
  double lastAccessTime;

  Texture2D chunkTexture;
  bool hasChunkTexture;
  bool needsTextureUpdate;

  TileChunk(ChunkCoord coord, b2Vec2 worldPos);
  ~TileChunk();

  /// Generate tiles for this chunk using the provided tileset
  void generateTiles(Tileset *tileset);

  /// Update all tiles in this chunk
  void update();

  /// Render chunk using individual tile rendering
  void render();

  /// Render chunk using optimized texture method
  void renderOptimized();

  /// Generate combined texture for entire chunk
  void generateChunkTexture();

  /// Mark chunk texture as needing regeneration
  void markTextureForUpdate();

  /// Get tile at local coordinates within chunk
  Tile *getTileAt(int localX, int localY);

  b2Vec2 getWorldPosition() const { return worldPosition; }
  b2Vec2 getWorldSize() const;
};

class ChunkManager {
private:
  Tileset *parentTileset;
  std::unordered_map<ChunkCoord, std::unique_ptr<TileChunk>, ChunkCoord::Hash>
      activeChunks;
  std::unordered_set<ChunkCoord, ChunkCoord::Hash> loadingChunks;

  int worldChunksX, worldChunksY;
  b2Vec2 worldPosition, worldSize;

  b2Vec2 lastCameraPos;
  b2Vec2 cameraVelocity;
  bool hasPreviousCameraPos;

  mutable int framesSinceCleanup;
  mutable double totalRenderTime;
  mutable int renderCalls;

public:
  ChunkManager(Tileset *tileset, b2Vec2 worldPos, b2Vec2 worldSz);
  ~ChunkManager() = default;

  /// Update chunk system based on camera position and view
  void update(b2Vec2 cameraPos, b2Vec2 viewSize, float zoom);

  /// Render visible chunks
  void render(b2Vec2 cameraPos, b2Vec2 viewSize, float zoom);

  /// Load chunks around specified world position within distance
  void loadChunksAroundPosition(b2Vec2 worldPos, float distance);

  /// Unload chunks that are too far from camera
  void unloadDistantChunks(b2Vec2 cameraPos, float distance);

  /// Clean up old unused chunks to free memory
  void cleanupOldChunks();

  /// Get chunk at specific chunk coordinates
  TileChunk *getChunkAt(ChunkCoord coord);

  /// Get chunk containing world position
  TileChunk *getChunkAtWorldPosition(b2Vec2 worldPos);

  /// Get tile at world position
  Tile *getTileAtWorldPosition(b2Vec2 worldPos);

  /// Get tile at grid coordinates
  Tile *getTileAt(int gridX, int gridY);

  /// Convert world position to chunk coordinates
  ChunkCoord worldToChunkCoord(b2Vec2 worldPos) const;

  /// Convert chunk coordinates to world position
  b2Vec2 chunkCoordToWorld(ChunkCoord coord) const;

  /// Convert world position to local tile coordinates within chunk
  b2Vec2 worldToLocalTileCoord(b2Vec2 worldPos, ChunkCoord chunkCoord) const;

  /// Check if chunk coordinates are within world bounds
  bool isValidChunkCoord(ChunkCoord coord) const;

  /// Get all tiles within radius of center position
  std::vector<Tile *> getTilesInRadius(b2Vec2 centerPos, float radius);

  /// Regenerate all tiles in area around center position
  void regenerateArea(b2Vec2 centerPos, float radius);

  /// Force regeneration of all chunk textures
  void regenerateAllChunkTextures();

  /// Clear all chunk textures to free memory
  void clearAllChunkTextures();

  /// Get approximate memory usage of chunk textures in bytes
  int getChunkTextureMemoryUsage() const;

  int getActiveChunkCount() const { return activeChunks.size(); }
  int getLoadingChunkCount() const { return loadingChunks.size(); }

  /// Log performance statistics
  void logPerformanceStats() const;
};