#pragma once

#include "box2d/box2d.h"
#include "entities/tiles/tile.hpp"
#include "entity.hpp"
#include "ga_manager.hpp"
#include "raylib.h"
#include <algorithm>
#include <memory>
#include <vector>

class Tileset;
class TileDirt;

class Flora : public Entity {
private:
  b2BodyId bodyId{b2_nullBodyId};
  float growth_stage; // 0.0 to 1.0
  float health;       // 0.0 to 1.0
  float energy;       // Current energy level

  // Genetic traits
  struct Genes {
    float growth_rate;
    float energy_consumption;
    float sunlight_requirement;
    float water_requirement;
    float max_size;
  } genes;

public:
  static constexpr const char *TEXTURE_KEY = "Flora";
  static constexpr float BASE_SIZE = 32.0f;

  b2Vec2 spawnPosition;

  Flora(b2Vec2 spawn_position);
  ~Flora();

  void ready() override;
  void update() override;
  void draw() override;

  // Physics setup
  void readyBody();

  // Growth and lifecycle methods
  void grow(float delta_time);
  void consumeResources();
  void produceEnergy(float sunlight, float water);
  bool canReproduce() const;
  std::unique_ptr<Flora> reproduce();

  // Getters
  b2Vec2 getPosition() const;
  float getGrowthStage() const { return growth_stage; }
  float getHealth() const { return health; }
  const Genes &getGenes() const { return genes; }

  // Setters
  void modifyHealth(float delta) {
    health = std::clamp(health + delta, 0.0f, 1.0f);
  }

  // Static spawn helpers
  static bool isValidSpawnPosition(const Tileset *tileset, b2Vec2 worldPos);
  static std::vector<b2Vec2>
  findValidSpawnPositionsNearDirt(const Tileset *tileset, b2Vec2 centerPos,
                                  float radius);
  static bool isDirtTile(const Tile *tile);
  static bool isWaterTile(const Tile *tile);
};