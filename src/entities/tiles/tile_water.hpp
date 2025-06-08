#pragma once

#include "tile.hpp"

class TileWater : public Tile {
public:
  static constexpr const char *TEXTURE_KEY = "TileWater";

  TileWater(b2Vec2 worldPos, b2Vec2 gridPos);

  // Static function to generate water texture (similar to Spawner::drawTexture)
  static Texture2D drawTexture();

  // Override draw method to use world coordinates
  void draw() override;
};