#pragma once

#include "box2d/box2d.h"
#include "entity.hpp"
#include "raylib.h"

class BaseTile : public Entity {
public:
  b2Vec2 worldPosition; // World position of the tile's bottom-left corner
  b2Vec2 gridPosition;  // Grid coordinates (x, y indices)

  BaseTile(b2Vec2 worldPos, b2Vec2 gridPos);

  void ready() override;
  void update() override;
  void
  draw() override; // Still need this for Entity interface, but will be empty

  // Utility methods
  bool containsWorldPoint(b2Vec2 worldPoint) const;
  b2Vec2 getCenter() const;

  // For centralized rendering
  virtual int getTextureKey() const = 0;

  // Get screen position and size for batch rendering
  Vector2 getScreenPosition() const;
  Vector2 getScreenSize() const;
};