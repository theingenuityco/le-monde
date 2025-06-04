#pragma once

#include "texture_manager.hpp"
#include "tile.hpp"

class TileDirt : public Tile {
public:
  TileDirt(b2Vec2 worldPos, b2Vec2 gridPos);

  // Static function to generate dirt texture (similar to Spawner::drawTexture)
  static Texture2D drawTexture();

  // Public for batch rendering
  int getTextureKey() const override;
};