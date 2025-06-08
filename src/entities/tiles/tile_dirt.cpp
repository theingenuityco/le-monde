#include "tile_dirt.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include <algorithm>
#include <cstdlib>
#include <ctime>

TileDirt::TileDirt(b2Vec2 worldPos, b2Vec2 gridPos) : Tile(worldPos, gridPos) {}

Texture2D TileDirt::drawTexture() {
  Vector2 tileSize = Coordinate::WorldToScreen(Constants::TILE_SIZE);

  // Create a base dirt color image using constant
  Image image =
      GenImageColor(tileSize.x, tileSize.y, Constants::TILE_DIRT_COLOR);

  // Add some texture variation with random noise
  srand(static_cast<unsigned int>(time(nullptr)));

  for (int x = 0; x < tileSize.x; x++) {
    for (int y = 0; y < tileSize.y; y++) {
      // Add random variation to create a more natural soil texture
      if (rand() % 8 == 0) {
        Color variation;
        int brightness = rand() % 20 - 10; // Subtle variation
        variation.r =
            std::clamp(Constants::TILE_DIRT_COLOR.r + brightness, 0, 255);
        variation.g =
            std::clamp(Constants::TILE_DIRT_COLOR.g + brightness, 0, 255);
        variation.b =
            std::clamp(Constants::TILE_DIRT_COLOR.b + brightness, 0, 255);
        variation.a = 255;
        ImageDrawPixel(&image, x, y, variation);
      }
    }
  }

  // Add some darker spots to simulate soil variations
  for (int i = 0; i < 7; i++) {
    int x = rand() % (int)tileSize.x;
    int y = rand() % (int)tileSize.y;
    int radius = rand() % 4 + 1;
    ImageDrawCircle(&image, x, y, radius, Constants::TILE_DIRT_DARK_SPOT_COLOR);
  }

  Texture2D dirtTexture = LoadTextureFromImage(image);
  UnloadImage(image);
  return dirtTexture;
}

void TileDirt::draw() {
  // Draw dirt tile using world coordinates
  Coordinate::DrawRectangleWorld(worldPosition, Constants::TILE_SIZE,
                                 Constants::TILE_DIRT_COLOR);
}