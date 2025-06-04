#include "texture_manager.hpp"
#include "entities/creatures/piki.hpp"
#include "entities/spawner.hpp"
#include "entities/tiles/tile_dirt.hpp"

Texture2D TextureManager::drawTexture(const TextureKey &key) {
  switch (key) {
  case TextureKey::Spawner:
    return Spawner::drawTexture();
  case TextureKey::Piki:
    return Piki::drawTexture();
  case TextureKey::TILE_DIRT:
    return TileDirt::drawTexture();
  }
}

void TextureManager::setTexture(const TextureKey &key,
                                const Texture2D &texture) {
  textures[key] = texture;
}

void TextureManager::loadAll() {
  setTexture(TextureKey::Spawner, Spawner::drawTexture());
  setTexture(TextureKey::Piki, Piki::drawTexture());
  setTexture(TextureKey::TILE_DIRT, TileDirt::drawTexture());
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
