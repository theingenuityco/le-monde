#include "constants.hpp"
#include "entity.hpp"
#include "ga_manager.hpp"
#include "raylib.h"
#include "texture_manager.hpp"

// Forward declaration for callback
class Creature;

class Spawner : public Entity {
public:
  b2Vec2 position;
  b2Rot rotation;
  static constexpr TextureKey TEXTURE_KEY = TextureKey::Spawner;
  static Texture2D drawTexture();
  Constants::Family family = Constants::Family::None;
  b2BodyId bodyId;
  double size = Constants::SPAWNER_SIZE;
  double areaSize = Constants::SPAWNER_AREA_SIZE;

  double maxSpawnWaitTime = 1.0;
  double spawnWaitTime = 0.0;

  Spawner();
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
