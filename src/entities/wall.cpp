#include "wall.hpp"
#include "coordinate.hpp"
#include "game.hpp"

Wall::Wall(b2Vec2 position, b2Vec2 size)
    : Entity(EntityType::Entity2D), position(position), size(size) {}

Wall::~Wall() {
  // Clean up physics body to prevent memory leak
  if (b2Body_IsValid(bodyId)) {
    b2DestroyBody(bodyId);
  }
}

void Wall::ready() {
  auto &game = Game::getInstance();
  b2BodyDef bodyDef = b2DefaultBodyDef();
  bodyDef.type = b2_staticBody;
  bodyDef.position = (b2Vec2){position.x + size.x / 2, position.y + size.y / 2};
  bodyId = b2CreateBody(game.physicsWorldId, &bodyDef);
  b2Polygon box = b2MakeBox(size.x / 2, size.y / 2);
  b2ShapeDef shapeDef = b2DefaultShapeDef();
  b2CreatePolygonShape(bodyId, &shapeDef, &box);
}

void Wall::draw() {
  Vector2 screenPos = Coordinate::WorldToScreen(position);
  Vector2 screenSize = Coordinate::WorldToScreen(size);
  DrawRectangle(screenPos.x, screenPos.y, screenSize.x, screenSize.y,
                LIGHTGRAY);
}

void Wall::update() {}