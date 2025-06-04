#include "base_tile.hpp"
#include "constants.hpp"
#include "coordinate.hpp"

BaseTile::BaseTile(b2Vec2 worldPos, b2Vec2 gridPos)
    : Entity(EntityType::Entity2D), worldPosition(worldPos),
      gridPosition(gridPos) {}

void BaseTile::ready() {
  // Base tiles don't need special initialization
}

void BaseTile::update() {
  // Base tiles are generally static
}

void BaseTile::draw() {
  // Empty - rendering is handled centrally by the tileset
}

bool BaseTile::containsWorldPoint(b2Vec2 worldPoint) const {
  return worldPoint.x >= worldPosition.x &&
         worldPoint.x < worldPosition.x + Constants::TILE_SIZE.x &&
         worldPoint.y >= worldPosition.y &&
         worldPoint.y < worldPosition.y + Constants::TILE_SIZE.y;
}

b2Vec2 BaseTile::getCenter() const {
  return {worldPosition.x + Constants::TILE_SIZE.x * 0.5f,
          worldPosition.y + Constants::TILE_SIZE.y * 0.5f};
}

Vector2 BaseTile::getScreenPosition() const {
  return Coordinate::WorldToScreen(worldPosition);
}

Vector2 BaseTile::getScreenSize() const {
  return Coordinate::WorldToScreen(Constants::TILE_SIZE);
}