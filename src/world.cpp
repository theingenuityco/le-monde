#include "world.hpp"
#include "constants.hpp"
#include "entities/background.hpp"
#include "entities/creatures/piki.hpp"
#include "entities/flora/flora.hpp"
#include "entities/spawner.hpp"
#include "entities/tiles/tile_dirt.hpp"
#include "entities/tiles/tile_water.hpp"
#include "entities/tileset.hpp"
#include "entities/wall.hpp"
#include "genetic_algo.hpp"
#include <random>

World::World(Game *game) : game(game), tileset(nullptr) {}

void World::createBackground() {
  Background background;
  game->addEntity(std::make_unique<Background>(background));
}

void World::createTileset() {
  auto tilesetEntity = std::make_unique<Tileset>();
  tileset = tilesetEntity.get(); // Store raw pointer for access
  game->addEntity(std::move(tilesetEntity));
}

void World::createInitialSpawner() {
  // For infinite worlds, spawn at origin (0,0) with default area size
  b2Vec2 spawnPosition = {0.0f, 0.0f};
  auto spawner =
      std::make_unique<Spawner>(spawnPosition, Constants::SPAWNER_AREA_SIZE);
  spawner->rotation = b2MakeRot(0);
  spawner->family = Constants::Family::Piki;
  game->addEntity(std::move(spawner));
}

void World::createInitialFlora() {
  if (!tileset)
    return;

  // Wait for chunks to be loaded and generated
  tileset->update(); // This will trigger chunk loading

  // Search in a 1000 unit radius around origin
  const float searchRadius = 1000.0f;
  TraceLog(
      LOG_INFO,
      "🌱 Searching for flora spawn positions in radius %.2f around origin",
      searchRadius);

  // Wait a few frames for chunks to generate
  for (int i = 0; i < 3; i++) {
    tileset->update();
  }

  // Get all tiles in radius
  auto tilesInRadius = tileset->getTilesInRadius(b2Vec2{0, 0}, searchRadius);
  std::vector<b2Vec2> validPositions;
  const float tileSize = Constants::TILE_SIZE.x;

  // Check each tile in radius
  for (const Tile *tile : tilesInRadius) {
    // Skip if not a water tile
    if (!dynamic_cast<const TileWater *>(tile)) {
      continue;
    }

    // Get the water tile's position
    b2Vec2 waterPos = tile->worldPosition;

    // Check adjacent tiles for dirt
    const b2Vec2 offsets[] = {
        {tileSize, 0},  // Right
        {-tileSize, 0}, // Left
        {0, tileSize},  // Down
        {0, -tileSize}, // Up
    };

    // Check each adjacent position
    for (const auto &offset : offsets) {
      b2Vec2 neighborPos = b2Add(waterPos, offset);

      // Skip if this position is outside our search radius
      b2Vec2 toCenter = b2Sub(neighborPos, b2Vec2{0, 0});
      if (b2Length(toCenter) > searchRadius) {
        continue;
      }

      // Check if neighbor is dirt
      Tile *neighborTile = tileset->getTileAtWorldPosition(neighborPos);
      if (neighborTile && dynamic_cast<const TileDirt *>(neighborTile)) {
        // Found a water tile next to dirt - add it as valid spawn position
        validPositions.push_back(waterPos);
        TraceLog(LOG_DEBUG,
                 "🌱 Found valid flora position at (%.2f, %.2f) - water tile "
                 "adjacent to dirt",
                 waterPos.x, waterPos.y);
        break; // No need to check other neighbors
      }
    }
  }

  TraceLog(LOG_INFO, "🌱 Found %zu valid flora spawn positions",
           validPositions.size());

  // Spawn up to 20 flora instances
  const int maxFlora = 20;
  const int numToSpawn =
      std::min(static_cast<int>(validPositions.size()), maxFlora);

  TraceLog(LOG_INFO, "🌱 Will spawn %d flora instances", numToSpawn);

  if (numToSpawn > 0) {
    // Randomly select positions if we have more than we need
    if (validPositions.size() > numToSpawn) {
      std::random_device rd;
      std::mt19937 gen(rd());
      std::shuffle(validPositions.begin(), validPositions.end(), gen);
      validPositions.resize(numToSpawn);
    }

    // Spawn flora at each selected position
    for (const auto &pos : validPositions) {
      TraceLog(LOG_INFO, "🌱 Spawning Naia at (%.2f, %.2f)", pos.x, pos.y);
      auto flora = std::make_unique<Flora>(pos, Constants::FloralFamily::Naia);
      game->addEntity(std::move(flora));
    }
  } else {
    TraceLog(LOG_WARNING, "⚠️ No valid positions found for flora spawning!");
  }
}

void World::createDummyWorld() {
  TraceLog(LOG_INFO, "🧪 Creating dummy world with single dirt tile at origin");

  if (!tileset) {
    TraceLog(LOG_ERROR, "❌ Tileset is null - cannot create dummy world");
    return;
  }

  // Enable debug mode on the tileset for simple terrain generation
  tileset->setDebugMode(true);

  TraceLog(LOG_INFO, "🧪 Debug mode enabled - tileset will generate single "
                     "dirt tile at origin");
  TraceLog(
      LOG_INFO,
      "🧪 Dummy world setup complete - tiles will be generated as chunks load");
}

Tile *World::getTileAtWorldPosition(b2Vec2 worldPos) const {
  if (tileset) {
    return tileset->getTileAtWorldPosition(worldPos);
  }
  return nullptr;
}

std::vector<Tile *> World::getTilesInRadius(b2Vec2 centerPos,
                                            float radius) const {
  if (tileset) {
    return tileset->getTilesInRadius(centerPos, radius);
  }
  return std::vector<Tile *>();
}

// void World::createCreatures() {
//   GeneticAlgorithm ga(14, 2);
//   for (int i = 0; i < 12; i++) {
//     for (int j = 0; j < 12; j++) {
//       const b2Vec2 position = {i * 20.0f, j * 20.0f};
//       auto creature = std::make_unique<Piki>(
//           game->physicsWorldId, position,
//           b2MakeRot((rand() / (float)RAND_MAX) * 4.0f * M_PI -
//                     2.0f * M_PI)); // Random angle between -2π and 2π
//       creature->addGenome(ga.acquireGenome());
//       game->addEntity(std::move(creature));
//     }
//   }
// }