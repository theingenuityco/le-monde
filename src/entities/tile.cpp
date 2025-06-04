#include "tile.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "raylib.h"
#include <algorithm>
#include <cmath>

static noise::module::Perlin tileNoiseGenerator;
static bool noiseInitialized = false;

Tile::Tile(TileType type, b2Vec2 worldPos, b2Vec2 gridPos)
    : Entity(EntityType::Entity2D), tileType(type), worldPosition(worldPos),
      gridPosition(gridPos), height(0.0f), hasCollision(false),
      noiseValue(0.0f), moistureLevel(0.0f), temperatureLevel(0.0f) {

  // Initialize noise generator if not already done
  if (!noiseInitialized) {
    tileNoiseGenerator.SetSeed(42);
    tileNoiseGenerator.SetFrequency(0.01);
    tileNoiseGenerator.SetPersistence(0.5);
    tileNoiseGenerator.SetLacunarity(2.0);
    tileNoiseGenerator.SetOctaveCount(4);
    noiseInitialized = true;
  }

  calculateNoise();
  generateTileProperties();
}

void Tile::ready() {}

void Tile::update() {
  // Tiles are generally static, but this could be used for animated tiles
}

void Tile::calculateNoise() {
  float scale = 0.005f;
  b2Vec2 center = getCenter();

  // Primary terrain noise
  noiseValue =
      tileNoiseGenerator.GetValue(center.x * scale, center.y * scale, 0.0);

  // Moisture noise (different offset)
  moistureLevel = tileNoiseGenerator.GetValue(center.x * scale + 1000.0,
                                              center.y * scale + 1000.0, 0.0);

  // Temperature noise (different offset)
  temperatureLevel = tileNoiseGenerator.GetValue(
      center.x * scale + 2000.0, center.y * scale + 2000.0, 0.0);

  // Normalize values to 0-1 range
  noiseValue = (noiseValue + 1.0f) * 0.5f;
  moistureLevel = (moistureLevel + 1.0f) * 0.5f;
  temperatureLevel = (temperatureLevel + 1.0f) * 0.5f;
}

void Tile::generateTileProperties() {
  // Determine tile type based on noise values if not explicitly set
  if (tileType == TileType::GRASS) { // Default case - determine from noise
    if (noiseValue < 0.2f) {
      if (moistureLevel > 0.6f) {
        tileType = TileType::WATER;
      } else {
        tileType = TileType::SAND;
      }
    } else if (noiseValue < 0.4f) {
      if (moistureLevel > 0.7f) {
        tileType = TileType::MUD;
      } else {
        tileType = TileType::DIRT;
      }
    } else if (noiseValue > 0.8f) {
      tileType = TileType::STONE;
    } else {
      tileType = TileType::GRASS;
    }
  }

  // Set properties based on tile type
  switch (tileType) {
  case TileType::GRASS:
    tileColor = {(unsigned char)std::min(255, 34 + (int)(noiseValue * 40)),
                 (unsigned char)std::min(255, 139 + (int)(noiseValue * 30)), 34,
                 255};
    height = noiseValue * 5.0f;
    hasCollision = false;
    break;

  case TileType::DIRT:
    tileColor = {(unsigned char)std::min(255, 139 + (int)(noiseValue * 40)),
                 (unsigned char)std::min(255, 69 + (int)(noiseValue * 30)), 19,
                 255};
    height = noiseValue * 3.0f;
    hasCollision = false;
    break;

  case TileType::STONE:
    tileColor = {(unsigned char)std::min(255, 105 + (int)(noiseValue * 50)),
                 (unsigned char)std::min(255, 105 + (int)(noiseValue * 50)),
                 (unsigned char)std::min(255, 105 + (int)(noiseValue * 50)),
                 255};
    height = noiseValue * 15.0f + 10.0f;
    hasCollision = true;
    break;

  case TileType::WATER:
    tileColor = {0, (unsigned char)std::min(255, 100 + (int)(noiseValue * 55)),
                 (unsigned char)std::min(255, 200 + (int)(noiseValue * 55)),
                 180};
    height = -noiseValue * 10.0f;
    hasCollision = false;
    break;

  case TileType::SAND:
    tileColor = {(unsigned char)std::min(255, 238 + (int)(noiseValue * 17)),
                 (unsigned char)std::min(255, 203 + (int)(noiseValue * 30)),
                 (unsigned char)std::min(255, 173 + (int)(noiseValue * 20)),
                 255};
    height = noiseValue * 2.0f;
    hasCollision = false;
    break;

  case TileType::MUD:
    tileColor = {(unsigned char)std::min(255, 101 + (int)(noiseValue * 30)),
                 (unsigned char)std::min(255, 67 + (int)(noiseValue * 20)), 33,
                 255};
    height = noiseValue * 1.0f;
    hasCollision = false;
    break;
  }
}

void Tile::draw() {
  Vector2 screenPos = Coordinate::WorldToScreen(worldPosition);
  Vector2 screenSize = Coordinate::WorldToScreen(Constants::TILE_SIZE);

  // Draw main tile
  DrawRectangle(screenPos.x, screenPos.y, screenSize.x, screenSize.y,
                tileColor);

  // Add height-based shading for 3D effect
  if (height > 0) {
    Color shadowColor = {0, 0, 0,
                         (unsigned char)(std::min(height * 10, 100.0f))};
    DrawRectangle(screenPos.x + 2, screenPos.y + 2, screenSize.x - 2,
                  screenSize.y - 2, shadowColor);
  }

  // Add subtle texture based on noise
  if (noiseValue > 0.6f) {
    Color accentColor = {(unsigned char)std::min(255, tileColor.r + 20),
                         (unsigned char)std::min(255, tileColor.g + 20),
                         (unsigned char)std::min(255, tileColor.b + 20), 100};
    float spotSize = screenSize.x * 0.1f;
    DrawCircle(screenPos.x + screenSize.x * 0.3f,
               screenPos.y + screenSize.y * 0.3f, spotSize, accentColor);
    DrawCircle(screenPos.x + screenSize.x * 0.7f,
               screenPos.y + screenSize.y * 0.7f, spotSize * 0.7f, accentColor);
  }

  // Water animation effect
  if (tileType == TileType::WATER) {
    static float waveTime = 0.0f;
    waveTime += 0.02f;
    Color waveColor = {
        255, 255, 255,
        (unsigned char)(30 + 20 * sin(waveTime + worldPosition.x * 0.01f))};
    DrawRectangle(screenPos.x, screenPos.y, screenSize.x, screenSize.y * 0.3f,
                  waveColor);
  }
}

bool Tile::containsWorldPoint(b2Vec2 worldPoint) const {
  return worldPoint.x >= worldPosition.x &&
         worldPoint.x < worldPosition.x + Constants::TILE_SIZE.x &&
         worldPoint.y >= worldPosition.y &&
         worldPoint.y < worldPosition.y + Constants::TILE_SIZE.y;
}

b2Vec2 Tile::getCenter() const {
  return {worldPosition.x + Constants::TILE_SIZE.x * 0.5f,
          worldPosition.y + Constants::TILE_SIZE.y * 0.5f};
}

Color Tile::getTileColor() const { return tileColor; }