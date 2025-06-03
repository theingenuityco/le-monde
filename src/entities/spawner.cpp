#include "spawner.hpp"
#include "entities/creatures/piki.hpp"
#include "game.hpp"

Texture2D Spawner::drawTexture() {
  float size = Constants::SPAWNER_SIZE * Coordinate::PPM;
  Image image = GenImageColor(size, size, BLANK);
  ImageDrawCircle(&image, size / 2, size / 2, size / 2, DARKGRAY);

  Texture2D spawnerTexture = LoadTextureFromImage(image);
  UnloadImage(image);
  return spawnerTexture;
}

Spawner::Spawner(Constants::Family family)
    : Entity(EntityType::Entity2D), family(family) {}

void Spawner::ready() { readyBody(); }

// create a texture for the spawner and add it to the texture manager

void Spawner::readyBody() {
  auto &game = Game::getInstance();
  b2BodyDef bodyDef = b2DefaultBodyDef();
  bodyDef.type = b2BodyType::b2_staticBody;
  bodyId = b2CreateBody(game.physicsWorldId, &bodyDef);
}

void Spawner::draw() {
  auto &textureManager = TextureManager::getInstance();
  Texture2D &spawnerTexture = textureManager.getTexture(TextureKey::Spawner);
  b2Vec2 worldPosition = b2Body_GetPosition(bodyId);
  b2Rot rotation = b2Body_GetRotation(bodyId);
  float angle = b2Rot_GetAngle(rotation);
  Vector2 position = Coordinate::WorldToScreen(worldPosition);

  DrawTextureEx(spawnerTexture, position, angle, 1.0f, WHITE);
}

void Spawner::update() { updateSpawnWaitTime(); }

void Spawner::updateSpawnWaitTime() {
  spawnWaitTime += GetFrameTime();
  if (spawnWaitTime >= maxSpawnWaitTime) {
    spawn();
    spawnWaitTime = 0.0;
  }
}

void Spawner::spawn() {
  auto &game = Game::getInstance();
  game.addEntity(std::make_unique<Piki>(game.physicsWorldId, (b2Vec2){0, 0},
                                        b2MakeRot(0.0f)));
}