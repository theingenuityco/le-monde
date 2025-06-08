#include "spawner.hpp"
#include "coordinate.hpp"
#include "entities/creatures/creature.hpp"
#include "entities/creatures/piki.hpp"
#include "game.hpp"
#include "texture_manager.hpp"

Texture2D Spawner::drawTexture() {
  const int TEXTURE_SIZE = 128; // Fixed texture size in pixels
  Image image = GenImageColor(TEXTURE_SIZE, TEXTURE_SIZE, BLANK);
  ImageDrawCircle(&image, TEXTURE_SIZE / 2, TEXTURE_SIZE / 2, TEXTURE_SIZE / 2,
                  DARKGRAY);

  Texture2D spawnerTexture = LoadTextureFromImage(image);
  UnloadImage(image);
  return spawnerTexture;
}

Spawner::Spawner(b2Vec2 position, float size)
    : Entity(EntityType::Entity2D), worldPosition(position), areaSize(size) {
  float worldSize = Constants::SPAWNER_SIZE; // Use world units directly
  spawnArea = {position.x - worldSize / 2, position.y - worldSize / 2,
               worldSize, worldSize};
}

Spawner::~Spawner() {
  // Clean up physics body to prevent memory leak
  if (b2Body_IsValid(bodyId)) {
    b2DestroyBody(bodyId);
  }
}

void Spawner::ready() { readyBody(); }

// create a texture for the spawner and add it to the texture manager

void Spawner::readyBody() {
  auto &game = Game::getInstance();
  b2BodyDef bodyDef = b2DefaultBodyDef();
  bodyDef.type = b2_staticBody;
  bodyDef.position = worldPosition;
  bodyDef.rotation = rotation;
  bodyId = b2CreateBody(game.physicsWorldId, &bodyDef);

  b2Circle circle;
  circle.radius = areaSize / 2;
  circle.center = (b2Vec2){0, 0};
  b2ShapeDef shapeDef = b2DefaultShapeDef();
  shapeDef.density = 1.0f;
  shapeDef.material.friction = 0.0f;
  shapeDef.material.restitution = 0.0f;

  b2CreateCircleShape(bodyId, &shapeDef, &circle);
}

void Spawner::draw() {
  // Draw spawner area boundary using world coordinates
  Coordinate::DrawCircleWorld(worldPosition, areaSize / 2.0f,
                              ColorAlpha(GREEN, 0.3f));

  // Draw center marker
  Coordinate::DrawCircleWorld(worldPosition, 0.1f, GREEN);
}

void Spawner::update() { updateSpawnWaitTime(); }

void Spawner::updateSpawnWaitTime() {
  spawnWaitTime += GetFrameTime();
  if (spawnWaitTime >= maxSpawnWaitTime) {
    spawn();
    spawnWaitTime = 0.0;
  }
}

// void Spawner::findOrCreateGa() {
//   if (!GAManager::getInstance().hasFamily(family)) {
//     GAManager::getInstance().addFamily(family, 1, 1);
//   }
// }

void Spawner::spawn() {
  auto &game = Game::getInstance();
  auto piki = std::make_unique<Piki>();

  // random position and rotation inside areaSize / 2 radius using cpp random
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_real_distribution<> dis(-M_PI, M_PI);
  // Add buffer zone: spawn from spawner radius + piki radius + small buffer to
  // area radius
  float minSpawnRadius =
      (areaSize / 2) + (Constants::PIKI_SIZE / 2) + 5.0f; // 5 unit buffer
  std::uniform_real_distribution<> dis2(minSpawnRadius, areaSize / 2);
  float randomAngle = dis(gen);
  float randomRadius = dis2(gen);
  piki->spawnPosition =
      worldPosition + b2Vec2{cos(randomAngle), sin(randomAngle)} * randomRadius;
  piki->spawnRotation = b2MakeRot(randomAngle);

  if (!GAManager::getInstance().hasFamily(family)) {
    GAManager::getInstance().addFamily(family, 14, 2);
  }

  auto ga = GAManager::getInstance().getGA(family);

  piki->addGenome(ga->acquireGenome());

  // Set the death callback
  piki->onDeath = &Spawner::onCreatureDeath;

  game.addEntity(std::move(piki));
}

void Spawner::onCreatureDeath(Creature *creature) {
  // Release the genome back to the genetic algorithm
  if (creature->genome) {
    GAManager::getInstance().releaseGenome(creature->family, creature->genome);
  }

  // Remove the creature from the game using deferred removal
  auto &game = Game::getInstance();
  game.removeEntityDeferred(creature->entityType, creature->entityId);
}