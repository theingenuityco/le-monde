#pragma once

#include "texture_manager.hpp"
#include "tile.hpp"

class TileWater : public Tile {
public:
  TileWater(b2Vec2 worldPos, b2Vec2 gridPos);

  // Static function to generate water texture (similar to
  // TileDirt::drawTexture)
  static Texture2D drawTexture();

  // Public for batch rendering
  int getTextureKey() const override;
};