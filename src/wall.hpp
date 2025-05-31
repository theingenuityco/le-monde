#pragma once

#include "box2d/box2d.h"
#include "object.hpp"
#include "raylib.h"

class Wall : public Object {
public:
  Vector2 position;
  Vector2 size;
  b2BodyId bodyId;

  Wall(Vector2 position, Vector2 size, b2WorldId worldId);
  void update();
  void draw();
};