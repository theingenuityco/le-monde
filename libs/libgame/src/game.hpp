#pragma once

#include "coordinate.hpp"
#include "entity.hpp"
#include "raylib.h"
#include <map>
#include <memory>
#include <utility>
#include <vector>

// Forward declaration
class GameCamera;

class Game {
public:
  static Game &getInstance() {
    static Game instance;
    return instance;
  }

  b2WorldId physicsWorldId;
  GameCamera *gameCamera;

  size_t numEntities;
  std::map<int, std::unique_ptr<Entity>> entities2d;
  std::map<int, std::unique_ptr<Entity>> entitiesGui;

  void createPhysicsWorld();
  void destroyPhysicsWorld();
  void addEntity(std::unique_ptr<Entity> entity);
  void removeEntity(EntityType entityType, int entityId);
  void removeEntityDeferred(EntityType entityType,
                            int entityId); // Deferred removal

  void update();
  void draw();
  void start();

private:
  Game();  // Make constructor private
  ~Game(); // Make destructor private

  // Prevent copying
  Game(const Game &) = delete;
  Game &operator=(const Game &) = delete;

  // Deferred removal system
  std::vector<std::pair<EntityType, int>> entitiesToRemove;
  void processDeferredRemovals();
};