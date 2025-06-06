#include "texture_manager.hpp"
#include "entities/creatures/piki.hpp"
#include "entities/spawner.hpp"
#include "entities/tiles/tile_dirt.hpp"
#include "entities/tiles/tile_water.hpp"

Texture2D TextureManager::drawTexture(const std::string &key) {
  if (key == Spawner::TEXTURE_KEY) {
    return Spawner::drawTexture();
  } else if (key == Piki::TEXTURE_KEY) {
    return Piki::drawTexture();
  } else if (key == TileDirt::TEXTURE_KEY) {
    return TileDirt::drawTexture();
  } else if (key == TileWater::TEXTURE_KEY) {
    return TileWater::drawTexture();
  }
  // Return empty texture if key not found
  return {0};
}

void TextureManager::setTexture(const std::string &key,
                                const Texture2D &texture) {
  textures[key] = texture;
}

void TextureManager::loadAll() {
  TraceLog(LOG_INFO, "🎨 Loading all textures...");
  setTexture(Spawner::TEXTURE_KEY, Spawner::drawTexture());
  TraceLog(LOG_INFO, "   ✅ Spawner texture loaded");
  setTexture(Piki::TEXTURE_KEY, Piki::drawTexture());
  TraceLog(LOG_INFO, "   ✅ Piki texture loaded");
  setTexture(TileDirt::TEXTURE_KEY, TileDirt::drawTexture());
  TraceLog(LOG_INFO, "   ✅ TileDirt texture loaded");
  setTexture(TileWater::TEXTURE_KEY, TileWater::drawTexture());
  TraceLog(LOG_INFO, "   ✅ TileWater texture loaded");
  TraceLog(LOG_INFO, "🎨 All textures loaded successfully");
}

Texture2D &TextureManager::getTexture(const std::string &key) {
  return textures[key];
}

void TextureManager::unloadAll() {
  for (auto &[key, texture] : textures) {
    UnloadTexture(texture);
  }
  textures.clear();
}
