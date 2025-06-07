#pragma once

#include "box2d/box2d.h"
#include "entity.hpp"
#include "raylib.h"

class Tile : public Entity {
public:
  b2Vec2 worldPosition; // World position of the tile's top-left corner (for
                        // rendering consistency)
  b2Vec2 gridPosition;  // Grid coordinates (x, y indices)

  // Physics support
  b2BodyId physicsBodyId{b2_nullBodyId}; // Box2D body for physics interactions
  bool hasPhysics{false};         // Whether this tile has physics enabled
  bool needsPhysicsUpdate{false}; // Flag for physics regeneration

  Tile(b2Vec2 worldPos, b2Vec2 gridPos);
  virtual ~Tile(); // Make destructor virtual for proper cleanup

  void ready() override;
  void update() override;
  void
  draw() override; // Still need this for Entity interface, but will be empty

  // Physics methods
  virtual bool shouldHavePhysics() const {
    return false;
  } // Override in derived classes
  virtual void createPhysicsBody();
  virtual void destroyPhysicsBody();
  virtual void updatePhysicsBody();
  bool isPhysicsBodyValid() const;
  void validatePhysicsAlignment(); // Validate alignment between render and
                                   // physics bodies

  // Physics position helpers
  b2Vec2 getPhysicsCenter() const;
  b2Vec2 getPhysicsHalfSize() const;
  b2Vec2 getPhysicsSize() const;

  // Debug visualization
  virtual void drawDebug();
  bool showDebug{false}; // Toggle for debug visualization

  // Utility methods
  bool containsWorldPoint(b2Vec2 worldPoint) const;
  b2Vec2 getCenter() const;

  // Get screen position and size for batch rendering
  Vector2 getScreenPosition() const;
  Vector2 getScreenSize() const;
};