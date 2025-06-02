#include "world.hpp"
#include "constants.hpp"
#include "coordinate.hpp"

World::World() : Object() {}

void World::ready() {}

void World::update() {}

void World::draw() {
  Vector2 screenPos = Coordinate::WorldToScreen(Constants::WORLD_POSITION);
  Vector2 screenSize = Coordinate::WorldToScreen(Constants::WORLD_SIZE);
  DrawRectangle(screenPos.x, screenPos.y, screenSize.x, screenSize.y,
                LIGHTGRAY);
}
