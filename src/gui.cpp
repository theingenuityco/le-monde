#include "gui.hpp"
#include "gui/toolbar.hpp"
#include "raylib.h"

Gui::Gui(Game *game) : game(game) {}

void Gui::createToolbar() {
  Toolbar toolbar;
  game->addEntity(std::make_unique<Toolbar>(toolbar));
}
