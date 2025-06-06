#pragma once

#include "tile.hpp"

class TileDirt : public Tile {
public:
  static constexpr const char *TEXTURE_KEY = "TileDirt";

  TileDirt(b2Vec2 worldPos, b2Vec2 gridPos);

  // Static function to generate dirt texture (similar to Spawner::drawTexture)
  static Texture2D drawTexture();
};