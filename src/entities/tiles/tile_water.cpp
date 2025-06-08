#include "tile_water.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include <algorithm>
#include <cstdlib>
#include <ctime>

TileWater::TileWater(b2Vec2 worldPos, b2Vec2 gridPos)
    : Tile(worldPos, gridPos) {}

Texture2D TileWater::drawTexture() {
  Vector2 tileSize = Coordinate::WorldToScreen(Constants::TILE_SIZE);

  // Create a base water color image
  Color baseColor = {64, 164, 223, 255}; // Blue water color
  Image image = GenImageColor(tileSize.x, tileSize.y, baseColor);

  // Add some texture variation with random noise for water ripples
  srand(static_cast<unsigned int>(time(nullptr)) +
        1000); // Different seed than dirt

  for (int x = 0; x < tileSize.x; x++) {
    for (int y = 0; y < tileSize.y; y++) {
      // Add random variation to create water ripple effects
      if (rand() % 15 == 0) { // 6.7% chance for variation (less than dirt)
        Color variation;
        int brightness =
            rand() % 30 - 15; // Random brightness change (-15 to +15)
        variation.r = std::clamp(baseColor.r + brightness, 0, 255);
        variation.g = std::clamp(baseColor.g + brightness, 0, 255);
        variation.b = std::clamp(baseColor.b + brightness, 0, 255);
        variation.a = 255;
        ImageDrawPixel(&image, x, y, variation);
      }
    }
  }

  // Add some lighter spots to simulate water highlights
  for (int i = 0; i < 8; i++) {
    int x = rand() % (int)tileSize.x;
    int y = rand() % (int)tileSize.y;
    int radius = rand() % 2 + 1;
    Color lightSpot = {104, 204, 255,
                       200}; // Lighter blue with some transparency
    ImageDrawCircle(&image, x, y, radius, lightSpot);
  }

  // Add some darker spots to simulate water depth
  for (int i = 0; i < 3; i++) {
    int x = rand() % (int)tileSize.x;
    int y = rand() % (int)tileSize.y;
    int radius = rand() % 4 + 2;
    Color darkSpot = {44, 124, 183, 255}; // Darker blue
    ImageDrawCircle(&image, x, y, radius, darkSpot);
  }

  Texture2D waterTexture = LoadTextureFromImage(image);
  UnloadImage(image);
  return waterTexture;
}

void TileWater::draw() {
  // Draw water tile using world coordinates
  Coordinate::DrawRectangleWorld(worldPosition, Constants::TILE_SIZE,
                                 Constants::TILE_WATER_COLOR);
}