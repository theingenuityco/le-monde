#pragma once

#include "box2d/box2d.h"
#include "raylib.h"
#include "tiles/tile.hpp"
#include <memory>
#include <vector>

// Forward declarations
class Tileset;

// Chunk configuration constants
constexpr int CHUNK_SIZE = 128;
constexpr bool ENABLE_CHUNK_PHYSICS = true;
constexpr bool USE_COMPOUND_PHYSICS_BODIES = true;
constexpr float PHYSICS_LOAD_DISTANCE = 800.0f;
constexpr float PHYSICS_UNLOAD_DISTANCE = 1000.0f;
constexpr int MAX_PHYSICS_BODIES_PER_CHUNK = 256;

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

  // Texture optimization
  Texture2D chunkTexture;
  bool hasChunkTexture;
  bool needsTextureUpdate;

  // Physics management
  bool hasPhysics{false};
  bool needsPhysicsUpdate{false};
  b2BodyId compoundPhysicsBodyId{b2_nullBodyId};
  std::vector<b2BodyId> individualPhysicsBodies;
  bool useCompoundPhysics{true};
  float physicsLoadDistance{PHYSICS_LOAD_DISTANCE};

  TileChunk(ChunkCoord coord, b2Vec2 worldPos);
  ~TileChunk();

  // Tile management
  void generateTiles(Tileset *tileset);
  void update();
  Tile *getTileAt(int localX, int localY);

  // Rendering
  void render();
  void renderOptimized();
  void generateChunkTexture();
  void markTextureForUpdate();

  // Physics management
  void generatePhysicsBodies();
  void destroyPhysicsBodies();
  void generateCompoundPhysicsBody();
  void generateIndividualPhysicsBodies();
  void updatePhysicsBasedOnDistance(b2Vec2 cameraPos);
  bool shouldHavePhysics(b2Vec2 cameraPos) const;

  // Utilities
  b2Vec2 getWorldPosition() const { return worldPosition; }
  b2Vec2 getWorldSize() const;
};