#pragma once

#include "box2d/box2d.h"
#include "object.hpp"
#include "raylib.h"

class World : public Object {
public:
  World();
  void ready();
  void update();
  void draw();
};
