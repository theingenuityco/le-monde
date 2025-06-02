#pragma once

#include "game.hpp"
#include "raylib.h"

class Toolbar : public Entity {
public:
  int numInventorySlots = 10;
  bool pikisButtonPressed = false;
  Texture2D pikisTexture;

  Toolbar();
  ~Toolbar() override;
  void ready() override;
  void update() override;
  void draw() override;
};