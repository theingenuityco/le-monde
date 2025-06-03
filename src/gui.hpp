#pragma once

#include "game.hpp"

class Gui {
public:
  Game *game;
  Gui(Game *game);
  void createToolbar();
};
