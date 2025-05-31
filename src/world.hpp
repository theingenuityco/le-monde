#pragma once

#include "box2d/box2d.h"
#include "object.hpp"
#include "raylib.h"

class World : public Object {
public:
  Vector2 position;
  Vector2 size;
  b2WorldId b2worldId;
  World(Vector2 position, Vector2 size);
  void update();
  void draw();
};
