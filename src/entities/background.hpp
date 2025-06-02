#pragma once

#include "box2d/box2d.h"
#include "entity.hpp"
#include "raylib.h"

class Background : public Entity {
public:
  Background();
  void ready();
  void update();
  void draw();
};
