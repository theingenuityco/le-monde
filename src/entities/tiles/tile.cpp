#include "tile.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp" // Need this for physics world access
#include <cmath>    // For abs function in validation

Tile::Tile(b2Vec2 worldPos, b2Vec2 gridPos)
    : Entity(EntityType::Entity2D), worldPosition(worldPos),
      gridPosition(gridPos) {}

Tile::~Tile() { destroyPhysicsBody(); }

// Physics position helpers
b2Vec2 Tile::getPhysicsCenter() const {
  return {worldPosition.x + Constants::TILE_SIZE.x * 0.5f,
          worldPosition.y + Constants::TILE_SIZE.y * 0.5f};
}

b2Vec2 Tile::getPhysicsHalfSize() const {
  return {Constants::TILE_SIZE.x * 0.5f, Constants::TILE_SIZE.y * 0.5f};
}

b2Vec2 Tile::getPhysicsSize() const { return Constants::TILE_SIZE; }

void Tile::ready() {
  // Base tiles don't need special initialization by default
  // Derived classes can override this to create physics if needed
  if (shouldHavePhysics() && !hasPhysics) {
    createPhysicsBody();
  }
}

void Tile::update() {
  // Handle physics updates if needed
  if (needsPhysicsUpdate) {
    updatePhysicsBody();
    needsPhysicsUpdate = false;
  }
}

void Tile::draw() {
  // Empty - rendering is handled centrally by the tileset
  if (showDebug) {
    drawDebug();
  }
}

void Tile::drawDebug() {
  if (!hasPhysics)
    return;

  // Draw tile bounds (top-left based)
  Vector2 screenPos = Coordinate::WorldToScreen(worldPosition);
  Vector2 screenSize = Coordinate::WorldToScreen(getPhysicsSize());
  DrawRectangleLines(screenPos.x, screenPos.y, screenSize.x, screenSize.y, RED);

  // Draw physics center point
  Vector2 screenCenter = Coordinate::WorldToScreen(getPhysicsCenter());
  DrawCircle(screenCenter.x, screenCenter.y, 2, YELLOW);

  // Draw physics body position from Box2D
  if (b2Body_IsValid(physicsBodyId)) {
    b2Vec2 actualPos = b2Body_GetPosition(physicsBodyId);
    Vector2 screenActualPos = Coordinate::WorldToScreen(actualPos);
    DrawCircle(screenActualPos.x, screenActualPos.y, 3, GREEN);

    // Draw line between expected and actual if they differ
    float deltaX = abs(screenCenter.x - screenActualPos.x);
    float deltaY = abs(screenCenter.y - screenActualPos.y);
    if (deltaX > 1.0f || deltaY > 1.0f) {
      DrawLineEx(screenCenter, screenActualPos, 1, RED);
    }
  }

  // Draw half-size indicators
  b2Vec2 halfSize = getPhysicsHalfSize();
  Vector2 screenHalfSize = Coordinate::WorldToScreen(halfSize);
  DrawLineEx({screenCenter.x - screenHalfSize.x, screenCenter.y},
             {screenCenter.x + screenHalfSize.x, screenCenter.y}, 1, BLUE);
  DrawLineEx({screenCenter.x, screenCenter.y - screenHalfSize.y},
             {screenCenter.x, screenCenter.y + screenHalfSize.y}, 1, BLUE);
}

// Physics methods implementation
void Tile::createPhysicsBody() {
  if (hasPhysics || !shouldHavePhysics()) {
    return; // Already has physics or shouldn't have physics
  }

  auto &game = Game::getInstance();
  if (!b2World_IsValid(game.physicsWorldId)) {
    return; // Physics world not available
  }

  // Create static body for tile at its center
  b2BodyDef bodyDef = b2DefaultBodyDef();
  bodyDef.type = b2_staticBody;
  bodyDef.position = getPhysicsCenter(); // Use helper method
  physicsBodyId = b2CreateBody(game.physicsWorldId, &bodyDef);

  // Create box shape centered at the body's origin
  b2Polygon box = b2MakeBox(getPhysicsHalfSize().x, getPhysicsHalfSize().y);

  b2ShapeDef shapeDef = b2DefaultShapeDef();
  shapeDef.density = 1.0f;
  shapeDef.material.friction = 0.7f;    // Dirt-like friction
  shapeDef.material.restitution = 0.1f; // Low bounce

  b2CreatePolygonShape(physicsBodyId, &shapeDef, &box);
  hasPhysics = true;

  // Validate physics body alignment with render position
  validatePhysicsAlignment();
}

void Tile::validatePhysicsAlignment() {
  if (!hasPhysics || !b2Body_IsValid(physicsBodyId)) {
    return;
  }

  b2Vec2 expectedCenter = getPhysicsCenter();
  b2Vec2 actualPosition = b2Body_GetPosition(physicsBodyId);

  float deltaX = abs(expectedCenter.x - actualPosition.x);
  float deltaY = abs(expectedCenter.y - actualPosition.y);

  // Use relative tolerance based on tile size
  const float RELATIVE_TOLERANCE = Constants::TILE_SIZE.x * 0.0001f;

  if (deltaX > RELATIVE_TOLERANCE || deltaY > RELATIVE_TOLERANCE) {
    TraceLog(LOG_WARNING, "⚠️  Physics body misalignment detected!");
    TraceLog(LOG_WARNING, "   Expected center: (%.3f, %.3f)", expectedCenter.x,
             expectedCenter.y);
    TraceLog(LOG_WARNING, "   Actual position: (%.3f, %.3f)", actualPosition.x,
             actualPosition.y);
    TraceLog(LOG_WARNING, "   World position: (%.3f, %.3f)", worldPosition.x,
             worldPosition.y);
    TraceLog(LOG_WARNING, "   Delta: (%.6f, %.6f) exceeds tolerance %.6f",
             deltaX, deltaY, RELATIVE_TOLERANCE);
  }
}

void Tile::destroyPhysicsBody() {
  if (hasPhysics && b2Body_IsValid(physicsBodyId)) {
    b2DestroyBody(physicsBodyId);
    physicsBodyId = b2_nullBodyId;
    hasPhysics = false;
  }
}

void Tile::updatePhysicsBody() {
  if (shouldHavePhysics() && !hasPhysics) {
    createPhysicsBody();
  } else if (!shouldHavePhysics() && hasPhysics) {
    destroyPhysicsBody();
  }
}

bool Tile::isPhysicsBodyValid() const {
  return hasPhysics && b2Body_IsValid(physicsBodyId);
}

bool Tile::containsWorldPoint(b2Vec2 worldPoint) const {
  return worldPoint.x >= worldPosition.x &&
         worldPoint.x < worldPosition.x + Constants::TILE_SIZE.x &&
         worldPoint.y >= worldPosition.y &&
         worldPoint.y < worldPosition.y + Constants::TILE_SIZE.y;
}

b2Vec2 Tile::getCenter() const {
  return {worldPosition.x + Constants::TILE_SIZE.x * 0.5f,
          worldPosition.y + Constants::TILE_SIZE.y * 0.5f};
}

Vector2 Tile::getScreenPosition() const {
  return Coordinate::WorldToScreen(worldPosition);
}

Vector2 Tile::getScreenSize() const {
  return Coordinate::WorldToScreen(Constants::TILE_SIZE);
}