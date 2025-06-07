#include "world.hpp"
#include "constants.hpp"
#include "entities/background.hpp"
#include "entities/creatures/piki.hpp"
#include "entities/flora/flora.hpp"
#include "entities/spawner.hpp"
#include "entities/tileset.hpp"
#include "entities/wall.hpp"
#include "genetic_algo.hpp"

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
  Spawner *spawner = new Spawner();
  // For infinite worlds, spawn at origin (0,0)
  spawner->position = (b2Vec2){0.0f, 0.0f};
  spawner->rotation = b2MakeRot(0);
  spawner->family = Constants::Family::Piki;
  game->addEntity(std::unique_ptr<Spawner>(spawner));
}

void World::createInitialFlora() {
  if (!tileset)
    return;

  // Wait for chunks to be loaded and generated
  // First, ensure chunks are loaded around origin
  tileset->update(); // This will trigger chunk loading

  // Search in a larger radius that covers multiple chunks
  const float searchRadius = 2048.0f; // Doubled the radius for better coverage
  TraceLog(
      LOG_INFO,
      "🌱 Searching for flora spawn positions in radius %.2f around origin",
      searchRadius);
  TraceLog(LOG_INFO, "   Tile size: %.2f x %.2f world units",
           Constants::TILE_SIZE.x, Constants::TILE_SIZE.y);
  TraceLog(LOG_INFO, "   Search area: %.0f x %.0f world units",
           searchRadius * 2, searchRadius * 2);
  TraceLog(LOG_INFO, "   Search area in tiles: %.0f x %.0f tiles",
           (searchRadius * 2) / Constants::TILE_SIZE.x,
           (searchRadius * 2) / Constants::TILE_SIZE.y);

  // Wait a few frames for chunks to generate
  for (int i = 0; i < 3; i++) {
    tileset->update();
  }

  auto validPositions = Flora::findValidSpawnPositionsNearDirt(
      tileset, b2Vec2{0, 0}, searchRadius);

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
      TraceLog(LOG_INFO, "🌱 Spawning flora at (%.2f, %.2f)", pos.x, pos.y);
      auto flora = std::make_unique<Flora>(pos);
      game->addEntity(std::move(flora));
    }
  } else {
    TraceLog(LOG_WARNING, "⚠️ No valid positions found for flora spawning!");
  }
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