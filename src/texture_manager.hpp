#pragma once
#include "constants.hpp"
#include "raylib.h"
#include <memory>
#include <string>
#include <unordered_map>

class TextureManager {
public:
  static TextureManager &getInstance() {
    static TextureManager instance;
    return instance;
  }

  /// Draw a texture and store it with a key
  Texture2D drawTexture(const std::string &key);

  /// Set a texture by key
  void setTexture(const std::string &key, const Texture2D &texture);

  /// Get a texture by key
  Texture2D &getTexture(const std::string &key);

  /// Load all textures into memory
  void loadAll();

  /// Unload all textures from memory
  void unloadAll();

private:
  TextureManager() = default;
  ~TextureManager() { unloadAll(); }

  TextureManager(const TextureManager &) = delete;
  TextureManager &operator=(const TextureManager &) = delete;

  std::unordered_map<std::string, Texture2D> textures;
};