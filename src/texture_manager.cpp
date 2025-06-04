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
  setTexture(TextureKey::Spawner, Spawner::drawTexture());
  setTexture(TextureKey::Piki, Piki::drawTexture());
  setTexture(TextureKey::TileDirt, TileDirt::drawTexture());
  setTexture(TextureKey::TileWater, TileWater::drawTexture());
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
