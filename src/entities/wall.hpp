#pragma once

#include "box2d/box2d.h"
#include "entity.hpp"
#include "raylib.h"

class Wall : public Entity {
public:
  b2Vec2 position;
  b2Vec2 size;
  b2BodyId bodyId;

  Wall(b2Vec2 position, b2Vec2 size);
  ~Wall();
  void ready();
  void update();
  void draw();
};