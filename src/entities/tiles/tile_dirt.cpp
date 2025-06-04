#include "tile_dirt.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include <algorithm>
#include <cstdlib>
#include <ctime>

TileDirt::TileDirt(b2Vec2 worldPos, b2Vec2 gridPos)
    : BaseTile(worldPos, gridPos) {}

Texture2D TileDirt::drawTexture() {
  Vector2 tileSize = Coordinate::WorldToScreen(Constants::TILE_SIZE);

  // Create a base dirt color image
  Color baseColor = {139, 69, 19, 255}; // Brown dirt color
  Image image = GenImageColor(tileSize.x, tileSize.y, baseColor);

  // Add some texture variation with random noise
  srand(static_cast<unsigned int>(time(nullptr)));

  for (int x = 0; x < tileSize.x; x++) {
    for (int y = 0; y < tileSize.y; y++) {
      // Add random variation to create a more natural dirt texture
      if (rand() % 10 == 0) { // 10% chance for variation
        Color variation;
        int brightness =
            rand() % 40 - 20; // Random brightness change (-20 to +20)
        variation.r = std::clamp(baseColor.r + brightness, 0, 255);
        variation.g = std::clamp(baseColor.g + brightness, 0, 255);
        variation.b = std::clamp(baseColor.b + brightness, 0, 255);
        variation.a = 255;
        ImageDrawPixel(&image, x, y, variation);
      }
    }
  }

  // Add some darker spots to simulate dirt clumps
  for (int i = 0; i < 5; i++) {
    int x = rand() % (int)tileSize.x;
    int y = rand() % (int)tileSize.y;
    int radius = rand() % 3 + 1;
    Color darkSpot = {89, 49, 9, 255}; // Darker brown
    ImageDrawCircle(&image, x, y, radius, darkSpot);
  }

  Texture2D dirtTexture = LoadTextureFromImage(image);
  UnloadImage(image);
  return dirtTexture;
}

int TileDirt::getTextureKey() const {
  return static_cast<int>(TextureKey::TILE_DIRT);
}