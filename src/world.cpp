#include "world.hpp"
#include <stdexcept>
#include <stdio.h>

World::World(Vector2 position, Vector2 size) : Object() {
  if (size.x < 0) {
    throw std::invalid_argument("World size x must be positive");
  }
  if (size.y < 0) {
    throw std::invalid_argument("World size y must be positive");
  }
  this->position = position;
  this->size = size;

  b2SetLengthUnitsPerMeter(100.0f);
  b2WorldDef worldDef = b2DefaultWorldDef();
  worldDef.gravity = (b2Vec2){0.0f, 0.0f};
  b2worldId = b2CreateWorld(&worldDef);
  b2World_EnableSleeping(b2worldId, true);
}

void World::update() { b2World_Step(b2worldId, 1.0f / 120.0f, 4); }

void World::draw() {
  DrawRectangle(position.x, position.y, size.x, size.y, RAYWHITE);
}
