#pragma once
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

  // Load a texture and store it with a key
  void loadTexture(const std::string &key, const std::string &path);

  // Load a texture from an image and store it with a key
  void loadTextureFromImage(const std::string &key, Image image);

  // Get a texture by key
  Texture2D &getTexture(const std::string &key);

  // Check if a texture exists
  bool hasTexture(const std::string &key);

  // Unload all textures
  void unloadAll();

private:
  TextureManager() = default;
  ~TextureManager() { unloadAll(); }

  // Prevent copying
  TextureManager(const TextureManager &) = delete;
  TextureManager &operator=(const TextureManager &) = delete;

  std::unordered_map<std::string, Texture2D> textures;
};