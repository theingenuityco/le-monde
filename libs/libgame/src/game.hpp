#pragma once

#include "coordinate.hpp"
#include "object.hpp"
#include "raylib.h"
#include <map>
#include <memory>

// Forward declaration
class GameCamera;

class Game {
public:
  static const float PPM; // Pixels Per Meter - conversion factor between screen
                          // space and world space (100 pixels = 1 meter)
  static b2WorldId physicsWorldId; // Physics world id

  GameCamera *gameCamera;

  size_t numObjects;
  std::map<int, std::unique_ptr<Object>> objects;

  Game();
  ~Game();

  static void createPhysicsWorld();

  void addObject(std::unique_ptr<Object> object);
  void removeObject(int objectId);

  void update();
  void draw();
  void start();
};