#pragma once

#include "box2d/box2d.h"
#include "entity.hpp"
#include "noise/noise.h"
#include "raylib.h"

class Background : public Entity {
public:
  Background();
  void ready();
  void update();
  void draw();

private:
  void drawBaseBackground();
  void drawPatterns();
  void drawDebugGrid();

  // libnoise generator
  noise::module::Perlin noiseGenerator;

  bool showDebugGrid = false; // Flag to control grid visibility
};
