#pragma once

#include "box2d/box2d.h"
#include "raylib.h"
#include "tiles/tile.hpp"
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// Forward declarations
class Tileset;

// Chunk configuration - OPTIMIZED for better performance
constexpr int CHUNK_SIZE = 16; // REDUCED from 32x32 to 16x16 tiles per chunk
constexpr int MAX_ACTIVE_CHUNKS =
    32; // REDUCED from 256 to 32 for much lower memory usage
constexpr float CHUNK_LOAD_DISTANCE =
    1.0f; // REDUCED from 1.5f - more conservative loading
constexpr float CHUNK_UNLOAD_DISTANCE =
    2.0f; // REDUCED from 3.0f - unload sooner to free memory

struct ChunkCoord {
  int x, y;

  ChunkCoord(int x = 0, int y = 0) : x(x), y(y) {}

  bool operator==(const ChunkCoord &other) const {
    return x == other.x && y == other.y;
  }

  // Hash function for use in unordered containers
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
  std::vector<std::vector<std::unique_ptr<Tile>>>
      tiles; // CHUNK_SIZE x CHUNK_SIZE
  bool isGenerated;
  bool isDirty; // Needs re-rendering
  double lastAccessTime;

  TileChunk(ChunkCoord coord, b2Vec2 worldPos);
  ~TileChunk() = default;

  void generateTiles(Tileset *tileset);
  void update();
  void render();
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

  // World boundaries in chunk coordinates
  int worldChunksX, worldChunksY;
  b2Vec2 worldPosition, worldSize;

  // Performance tracking
  mutable int framesSinceCleanup;
  mutable double totalRenderTime;
  mutable int renderCalls;

public:
  ChunkManager(Tileset *tileset, b2Vec2 worldPos, b2Vec2 worldSz);
  ~ChunkManager() = default;

  // Core chunk management
  void update(b2Vec2 cameraPos, b2Vec2 viewSize, float zoom);
  void render(b2Vec2 cameraPos, b2Vec2 viewSize, float zoom);

  // Chunk loading/unloading
  void loadChunksAroundPosition(b2Vec2 worldPos, float distance);
  void unloadDistantChunks(b2Vec2 cameraPos, float distance);
  void cleanupOldChunks();

  // Chunk access
  TileChunk *getChunkAt(ChunkCoord coord);
  TileChunk *getChunkAtWorldPosition(b2Vec2 worldPos);
  Tile *getTileAtWorldPosition(b2Vec2 worldPos);
  Tile *getTileAt(int gridX, int gridY);

  // Utility functions
  ChunkCoord worldToChunkCoord(b2Vec2 worldPos) const;
  b2Vec2 chunkCoordToWorld(ChunkCoord coord) const;
  b2Vec2 worldToLocalTileCoord(b2Vec2 worldPos, ChunkCoord chunkCoord) const;
  bool isValidChunkCoord(ChunkCoord coord) const;

  // Area operations
  std::vector<Tile *> getTilesInRadius(b2Vec2 centerPos, float radius);
  void regenerateArea(b2Vec2 centerPos, float radius);

  // Debug and statistics
  int getActiveChunkCount() const { return activeChunks.size(); }
  int getLoadingChunkCount() const { return loadingChunks.size(); }
  void logPerformanceStats() const;
};