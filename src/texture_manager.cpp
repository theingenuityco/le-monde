#include "texture_manager.hpp"
#include "entities/creatures/piki.hpp"
#include "entities/flora/flora.hpp"
#include "entities/spawner.hpp"
#include "entities/tiles/tile_dirt.hpp"
#include "entities/tiles/tile_water.hpp"

Texture2D TextureManager::drawTexture(const std::string &key) {
  // Generate texture on-demand based on entity type
  if (key == Spawner::TEXTURE_KEY) {
    return Spawner::drawTexture();
  } else if (key == Piki::TEXTURE_KEY) {
    return Piki::drawTexture();
  } else if (key == TileDirt::TEXTURE_KEY) {
    return TileDirt::drawTexture();
  } else if (key == TileWater::TEXTURE_KEY) {
    return TileWater::drawTexture();
  } else if (key == Flora::TEXTURE_KEY) {
    // Flora is drawn dynamically, so we don't need a texture
    return {0};
  }
  // Return empty texture for unknown keys
  return {0};
}

void TextureManager::setTexture(const std::string &key,
                                const Texture2D &texture) {
  textures[key] = texture;
}

void TextureManager::loadAll() {
  // Pre-load all entity textures into memory for performance
  TraceLog(LOG_INFO, "🎨 Loading all textures...");
  setTexture(Spawner::TEXTURE_KEY, Spawner::drawTexture());
  setTexture(Piki::TEXTURE_KEY, Piki::drawTexture());
  setTexture(TileDirt::TEXTURE_KEY, TileDirt::drawTexture());
  setTexture(TileWater::TEXTURE_KEY, TileWater::drawTexture());
  // Flora is drawn dynamically, no texture needed
  TraceLog(LOG_INFO, "🎨 All textures loaded successfully");
}

Texture2D &TextureManager::getTexture(const std::string &key) {
  return textures[key];
}

void TextureManager::unloadAll() {
  // Clean up all textures from GPU memory
  for (auto &[key, texture] : textures) {
    UnloadTexture(texture);
  }
  textures.clear();
}
