#include "texture_manager.hpp"

void TextureManager::loadTexture(const std::string &key,
                                 const std::string &path) {
  if (textures.find(key) != textures.end()) {
    UnloadTexture(textures[key]);
  }
  textures[key] = LoadTexture(path.c_str());
}

void TextureManager::loadTextureFromImage(const std::string &key, Image image) {
  if (textures.find(key) != textures.end()) {
    UnloadTexture(textures[key]);
  }
  textures[key] = LoadTextureFromImage(image);
}

Texture2D &TextureManager::getTexture(const std::string &key) {
  if (textures.find(key) == textures.end()) {
    // Return a default texture or throw an exception
    static Texture2D defaultTexture = {0};
    return defaultTexture;
  }
  return textures[key];
}

bool TextureManager::hasTexture(const std::string &key) {
  return textures.find(key) != textures.end();
}

void TextureManager::unloadAll() {
  for (auto &[key, texture] : textures) {
    UnloadTexture(texture);
  }
  textures.clear();
}