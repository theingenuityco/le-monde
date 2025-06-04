#include "texture_manager.hpp"
#include "entities/creatures/piki.hpp"
#include "entities/spawner.hpp"
#include "entities/tiles/tile_dirt.hpp"
#include "entities/tiles/tile_water.hpp"

Texture2D TextureManager::drawTexture(const TextureKey &key) {
  switch (key) {
  case TextureKey::Spawner:
    return Spawner::drawTexture();
  case TextureKey::Piki:
    return Piki::drawTexture();
  case TextureKey::TileDirt:
    return TileDirt::drawTexture();
  case TextureKey::TileWater:
    return TileWater::drawTexture();
  }
}

void TextureManager::setTexture(const TextureKey &key,
                                const Texture2D &texture) {
  textures[key] = texture;
}

void TextureManager::loadAll() {
  TraceLog(LOG_INFO, "🎨 Loading all textures...");
  setTexture(TextureKey::Spawner, Spawner::drawTexture());
  TraceLog(LOG_INFO, "   ✅ Spawner texture loaded");
  setTexture(TextureKey::Piki, Piki::drawTexture());
  TraceLog(LOG_INFO, "   ✅ Piki texture loaded");
  setTexture(TextureKey::TileDirt, TileDirt::drawTexture());
  TraceLog(LOG_INFO, "   ✅ TileDirt texture loaded");
  setTexture(TextureKey::TileWater, TileWater::drawTexture());
  TraceLog(LOG_INFO, "   ✅ TileWater texture loaded");
  TraceLog(LOG_INFO, "🎨 All textures loaded successfully");
}

Texture2D &TextureManager::getTexture(const TextureKey &key) {
  return textures[key];
}

void TextureManager::unloadAll() {
  for (auto &[key, texture] : textures) {
    UnloadTexture(texture);
  }
  textures.clear();
}
