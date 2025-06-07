#include "flora.hpp"
#include "box2d/box2d.h"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp"

Flora::Flora(b2Vec2 spawnPosition, Constants::FloralFamily family)
    : Entity(EntityType::Entity2D), spawnPosition(spawnPosition),
      family(family) {
  readyBody();
}

Flora::~Flora() {
  if (b2Body_IsValid(bodyId)) {
    b2DestroyBody(bodyId);
  }
}

void Flora::ready() {
  // The body is already created in the constructor
}

void Flora::readyBody() {
  auto &game = Game::getInstance();
  b2BodyDef bodyDef = b2DefaultBodyDef();
  bodyDef.type = b2_staticBody;
  bodyDef.position = spawnPosition;
  bodyId = b2CreateBody(game.physicsWorldId, &bodyDef);

  // Add circle shape
  b2Circle circle;
  circle.radius = Constants::NAIA_SIZE / 2.0f;
  circle.center = (b2Vec2){0, 0};

  b2ShapeDef shapeDef = b2DefaultShapeDef();
  shapeDef.density = 1.0f;
  shapeDef.material.friction = 0.3f;
  shapeDef.material.restitution = 0.2f;

  b2CreateCircleShape(bodyId, &shapeDef, &circle);
}

void Flora::update() {
  // Empty update function for now
  // We'll add growth and interaction logic later
}

void Flora::draw() {
  if (!b2Body_IsValid(bodyId))
    return;

  b2Vec2 worldPosition = b2Body_GetPosition(bodyId);
  Vector2 screenPos = Coordinate::WorldToScreen(worldPosition);

  switch (family) {
  case Constants::FloralFamily::None:
    // Do nothing for None case
    break;
  case Constants::FloralFamily::Naia:
    // Naia is rendered using the constant color
    DrawCircleV(screenPos, (Constants::NAIA_SIZE / 2.0f) * Coordinate::PPM,
                Constants::NAIA_COLOR);
    break;
  }
}

b2Vec2 Flora::getPosition() const {
  if (b2Body_IsValid(bodyId)) {
    return b2Body_GetPosition(bodyId);
  }
  return spawnPosition;
}