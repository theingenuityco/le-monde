#pragma once

#include "base_tile.hpp"
#include "texture_manager.hpp"

class TileDirt : public BaseTile {
public:
  TileDirt(b2Vec2 worldPos, b2Vec2 gridPos);

  // Static function to generate dirt texture (similar to Spawner::drawTexture)
  static Texture2D drawTexture();

  // Public for batch rendering
  int getTextureKey() const override;
};