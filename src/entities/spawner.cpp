#include "spawner.hpp"
#include "entities/creatures/creature.hpp"
#include "entities/creatures/piki.hpp"
#include "game.hpp"
#include "texture_manager.hpp"

Texture2D Spawner::drawTexture() {
  float size = Constants::SPAWNER_SIZE * Coordinate::PPM;
  Image image = GenImageColor(size, size, BLANK);
  ImageDrawCircle(&image, size / 2, size / 2, size / 2, DARKGRAY);

  Texture2D spawnerTexture = LoadTextureFromImage(image);
  UnloadImage(image);
  return spawnerTexture;
}

Spawner::Spawner() : Entity(EntityType::Entity2D) {}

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
  bodyDef.position = position;
  bodyDef.rotation = rotation;
  bodyId = b2CreateBody(game.physicsWorldId, &bodyDef);

  b2Circle circle;
  circle.radius = size / 2;
  circle.center = (b2Vec2){0, 0};
  b2ShapeDef shapeDef = b2DefaultShapeDef();
  shapeDef.density = 1.0f;
  shapeDef.material.friction = 0.0f;
  shapeDef.material.restitution = 0.0f;

  b2CreateCircleShape(bodyId, &shapeDef, &circle);
}

void Spawner::draw() {
  auto &textureManager = TextureManager::getInstance();
  Texture2D &spawnerTexture = textureManager.getTexture(Spawner::TEXTURE_KEY);
  b2Vec2 worldPosition = b2Body_GetPosition(bodyId);
  b2Rot rotation = b2Body_GetRotation(bodyId);
  float angle = b2Rot_GetAngle(rotation);
  Vector2 position = Coordinate::WorldToScreen(worldPosition);

  // Offset position to center the texture instead of drawing from top-left
  // corner
  Vector2 centeredPosition = {position.x - spawnerTexture.width / 2.0f,
                              position.y - spawnerTexture.height / 2.0f};

  DrawTextureEx(spawnerTexture, centeredPosition, angle, 1.0f, WHITE);

  // Draw circular boundary for spawn area
  float boundaryRadius = Coordinate::WorldToScreen(areaSize / 2);
  DrawCircleLines(position.x, position.y, boundaryRadius, GRAY);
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
      (size / 2) + (Constants::PIKI_SIZE / 2) + 5.0f; // 5 unit buffer
  std::uniform_real_distribution<> dis2(minSpawnRadius, areaSize / 2);
  float randomAngle = dis(gen);
  float randomRadius = dis2(gen);
  piki->spawnPosition =
      position + b2Vec2{cos(randomAngle), sin(randomAngle)} * randomRadius;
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