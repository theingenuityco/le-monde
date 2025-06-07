#include "flora.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "entities/tiles/tile_dirt.hpp"
#include "entities/tiles/tile_water.hpp"
#include "entities/tileset.hpp"
#include "game.hpp"
#include <algorithm>
#include <random>

Flora::Flora(b2Vec2 spawn_position)
    : Entity(EntityType::Entity2D), spawnPosition(spawn_position) {
  growth_stage = 0.2f; // Start with some initial growth
  health = 1.0f;
  energy = 1.0f; // Start with full energy

  // Initialize genes with some randomness
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_real_distribution<float> dist(0.8f, 1.2f); // ±20% variation

  genes.growth_rate = 0.5f * dist(gen);         // Increased growth rate
  genes.energy_consumption = 0.02f * dist(gen); // Reduced energy consumption
  genes.sunlight_requirement = 0.5f * dist(gen);
  genes.water_requirement = 0.5f * dist(gen);
  genes.max_size = 1.0f * dist(gen);
}

Flora::~Flora() {
  if (b2Body_IsValid(bodyId)) {
    b2DestroyBody(bodyId);
  }
}

void Flora::ready() { readyBody(); }

void Flora::readyBody() {
  auto &game = Game::getInstance();
  b2BodyDef bodyDef = b2DefaultBodyDef();
  bodyDef.type = b2_staticBody;
  bodyDef.position = spawnPosition;
  bodyId = b2CreateBody(game.physicsWorldId, &bodyDef);

  // Create a small circular collision shape
  b2Circle circle;
  circle.center = b2Vec2{0, 0};
  circle.radius = BASE_SIZE * 0.25f; // Smaller collision than visual size

  b2ShapeDef shapeDef = b2DefaultShapeDef();
  shapeDef.density = 1.0f;
  shapeDef.material.friction = 0.3f;
  shapeDef.material.restitution = 0.0f;

  b2CreateCircleShape(bodyId, &shapeDef, &circle);
}

void Flora::update() {
  // Basic survival checks
  consumeResources();

  // Simulate some basic energy production (temporary)
  produceEnergy(1.0f, 1.0f); // Assume perfect conditions for now

  // Only grow if healthy
  if (health > 0.5f && energy > genes.energy_consumption) {
    grow(GetFrameTime());
  }
}

void Flora::draw() {
  if (!b2Body_IsValid(bodyId))
    return;

  // Get the body position
  b2Vec2 worldPosition = b2Body_GetPosition(bodyId);
  Vector2 screenPos = Coordinate::WorldToScreen(worldPosition);

  // Calculate size based on growth stage (increased base size for better
  // visibility)
  float size = BASE_SIZE * (0.5f + growth_stage) * genes.max_size;

  // Draw the flora with a more visible appearance
  Color tint = ColorFromHSV(120.0f, 0.8f * health, 0.9f); // Brighter green
  DrawCircleV(screenPos, size * Coordinate::PPM, tint);

  // Draw a white outline for better visibility
  DrawCircleLines(static_cast<int>(screenPos.x), static_cast<int>(screenPos.y),
                  size * Coordinate::PPM, WHITE);

  // Debug: Draw position and stats
  DrawText(TextFormat("GS: %.2f", growth_stage),
           static_cast<int>(screenPos.x) + 10,
           static_cast<int>(screenPos.y) - 20, 10, WHITE);
}

void Flora::grow(float delta_time) {
  if (growth_stage < 1.0f) {
    float growth_amount = genes.growth_rate * delta_time;
    growth_stage = std::min(growth_stage + growth_amount, 1.0f);
    energy -= genes.energy_consumption * delta_time;
  }
}

void Flora::consumeResources() {
  // Basic energy consumption
  energy -= genes.energy_consumption * GetFrameTime();

  // If energy is depleted, health decreases
  if (energy < 0) {
    modifyHealth(-0.1f * GetFrameTime());
    energy = 0;
  }
}

void Flora::produceEnergy(float sunlight, float water) {
  // Calculate energy production based on environmental factors
  float sunlight_factor = std::min(sunlight / genes.sunlight_requirement, 1.0f);
  float water_factor = std::min(water / genes.water_requirement, 1.0f);

  float energy_production =
      0.1f * sunlight_factor * water_factor * growth_stage;
  energy = std::min(energy + energy_production, 1.0f);
}

bool Flora::canReproduce() const {
  return growth_stage >= 0.8f && health > 0.7f && energy > 0.6f;
}

std::unique_ptr<Flora> Flora::reproduce() {
  if (!canReproduce()) {
    return nullptr;
  }

  // Create spawn position slightly offset from parent
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_real_distribution<float> dist(-32.0f, 32.0f);
  b2Vec2 spawn_pos = {b2Body_GetPosition(bodyId).x + dist(gen),
                      b2Body_GetPosition(bodyId).y + dist(gen)};

  // Create offspring and consume energy
  energy -= 0.3f;
  return std::make_unique<Flora>(spawn_pos);
}

b2Vec2 Flora::getPosition() const {
  if (b2Body_IsValid(bodyId)) {
    return b2Body_GetPosition(bodyId);
  }
  return spawnPosition;
}

bool Flora::isDirtTile(const Tile *tile) {
  if (!tile)
    return false;
  // Check if the tile is a dirt tile using dynamic_cast
  return dynamic_cast<const TileDirt *>(tile) != nullptr;
}

bool Flora::isWaterTile(const Tile *tile) {
  if (!tile)
    return false;
  // Check if the tile is a water tile using dynamic_cast
  return dynamic_cast<const TileWater *>(tile) != nullptr;
}

bool Flora::isValidSpawnPosition(const Tileset *tileset, b2Vec2 worldPos) {
  if (!tileset) {
    TraceLog(LOG_WARNING, "⚠️ Flora spawn check failed: Tileset is null");
    return false;
  }

  // Get the tile at the spawn position
  Tile *targetTile = tileset->getTileAtWorldPosition(worldPos);
  if (!isWaterTile(targetTile)) {
    TraceLog(LOG_DEBUG,
             "❌ Flora spawn position (%.2f, %.2f) is not a water tile",
             worldPos.x, worldPos.y);
    return false; // Must be a water tile
  }

  // Check if there's at least one adjacent dirt tile
  const float tileSize = Constants::TILE_SIZE.x;
  const b2Vec2 offsets[] = {
      {tileSize, 0},  // Right
      {-tileSize, 0}, // Left
      {0, tileSize},  // Down
      {0, -tileSize}, // Up
  };

  for (const auto &offset : offsets) {
    b2Vec2 neighborPos = b2Add(worldPos, offset);
    Tile *neighborTile = tileset->getTileAtWorldPosition(neighborPos);
    if (isDirtTile(neighborTile)) {
      TraceLog(LOG_DEBUG,
               "✅ Found valid flora spawn at (%.2f, %.2f) - water tile "
               "adjacent to dirt "
               "at (%.2f, %.2f)",
               worldPos.x, worldPos.y, neighborPos.x, neighborPos.y);
      return true;
    }
  }

  TraceLog(LOG_DEBUG,
           "❌ Flora spawn position (%.2f, %.2f) has no adjacent dirt tiles",
           worldPos.x, worldPos.y);
  return false;
}

std::vector<b2Vec2>
Flora::findValidSpawnPositionsNearDirt(const Tileset *tileset, b2Vec2 centerPos,
                                       float radius) {
  std::vector<b2Vec2> validPositions;
  if (!tileset)
    return validPositions;

  // Get all tiles in radius
  auto tilesInRadius = tileset->getTilesInRadius(centerPos, radius);

  // For each dirt tile, check its empty neighbors
  for (const Tile *tile : tilesInRadius) {
    if (!isDirtTile(tile))
      continue;

    // Get tile's world position
    b2Vec2 tilePos = tile->worldPosition;
    const float tileSize = Constants::TILE_SIZE.x;

    // Check each adjacent position (including diagonals for more positions)
    const b2Vec2 offsets[] = {
        {tileSize, 0},         // Right
        {-tileSize, 0},        // Left
        {0, tileSize},         // Down
        {0, -tileSize},        // Up
        {tileSize, tileSize},  // Down-Right
        {-tileSize, tileSize}, // Down-Left
        {tileSize, -tileSize}, // Up-Right
        {-tileSize, -tileSize} // Up-Left
    };

    for (const auto &offset : offsets) {
      b2Vec2 potentialPos = b2Add(tilePos, offset);
      // Check if this position is within our search radius
      b2Vec2 toCenter = b2Sub(potentialPos, centerPos);
      if (b2Length(toCenter) > radius)
        continue;

      // Check if this is a valid spawn position
      if (isValidSpawnPosition(tileset, potentialPos)) {
        validPositions.push_back(potentialPos);
      }
    }
  }

  return validPositions;
}