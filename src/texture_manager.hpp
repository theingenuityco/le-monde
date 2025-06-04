#pragma once
#include "constants.hpp"
#include "raylib.h"
#include <memory>
#include <string>
#include <unordered_map>

enum class TextureKey {
  Spawner,
  Piki,
  TileDirt,
  TileWater,
};

class TextureManager {
public:
  static TextureManager &getInstance() {
    static TextureManager instance;
    return instance;
  }

  // Draw a texture and store it with a key
  Texture2D drawTexture(const TextureKey &key);

  // Set a texture by key
  void setTexture(const TextureKey &key, const Texture2D &texture);

  // Get a texture by key
  Texture2D &getTexture(const TextureKey &key);

  // Load all textures
  void loadAll();

  // Unload all textures
  void unloadAll();

private:
  TextureManager() = default;
  ~TextureManager() { unloadAll(); }

  // Prevent copying
  TextureManager(const TextureManager &) = delete;
  TextureManager &operator=(const TextureManager &) = delete;

  std::unordered_map<TextureKey, Texture2D> textures;
};