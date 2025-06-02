#pragma once

#include "coordinate.hpp"
#include "entity.hpp"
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

  size_t numEntities;
  std::map<int, std::unique_ptr<Entity>> entities2d;
  std::map<int, std::unique_ptr<Entity>> entitiesGui;

  Game();
  ~Game();

  static void createPhysicsWorld();

  void addEntity(std::unique_ptr<Entity> entity);
  void removeEntity(EntityType entityType, int entityId);

  void update();
  void draw();
  void start();
};