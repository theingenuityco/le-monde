#include "constants.hpp"
#include "entity.hpp"
#include "ga_manager.hpp"
#include "raylib.h"

// Forward declaration for callback
class Creature;

class Spawner : public Entity {
public:
  static constexpr const char *TEXTURE_KEY = "Spawner";

  b2Vec2 worldPosition;
  b2Rot rotation;
  static Texture2D drawTexture();
  Constants::Family family = Constants::Family::None;
  b2BodyId bodyId;
  double size = Constants::SPAWNER_SIZE;
  double areaSize = Constants::SPAWNER_AREA_SIZE;
  Rectangle spawnArea; // Area rectangle for spawn bounds

  double maxSpawnWaitTime = 0.2;
  double spawnWaitTime = 0.0;

  Spawner(b2Vec2 position = {0, 0}, float size = Constants::SPAWNER_AREA_SIZE);
  ~Spawner();

  void ready() override;
  void readyBody();
  static void onCreatureDeath(Creature *creature); // Static callback function
  void spawn();

  void findOrCreateGa();

  void update() override;
  void updateSpawnWaitTime();

  void draw() override;
};

// Note: Old GDScript code removed - replaced with C++ callback system
