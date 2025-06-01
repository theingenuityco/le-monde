#pragma once

#include "box2d/box2d.h"
#include "object.hpp"
#include "raylib.h"

class Wall : public Object {
public:
  b2Vec2 position;
  b2Vec2 size;
  b2BodyId bodyId;

  Wall(b2Vec2 position, b2Vec2 size);
  void ready();
  void update();
  void draw();
};