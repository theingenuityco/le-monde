#include "background.hpp"
#include "constants.hpp"
#include "coordinate.hpp"

Background::Background() : Entity(EntityType::Entity2D) {}

void Background::ready() {}

void Background::update() {}

void Background::draw() {
  Vector2 screenPos = Coordinate::WorldToScreen(Constants::WORLD_POSITION);
  Vector2 screenSize = Coordinate::WorldToScreen(Constants::WORLD_SIZE);
  DrawRectangle(screenPos.x, screenPos.y, screenSize.x, screenSize.y,
                LIGHTGRAY);
}
