#pragma once

#include "box2d/box2d.h"
#include "constants.hpp"
#include "entity.hpp"
#include "raylib.h"

class Flora : public Entity {
private:
  b2BodyId bodyId{b2_nullBodyId};

public:
  static constexpr const char *TEXTURE_KEY = "Flora";

  b2Vec2 spawnPosition;
  Constants::FloralFamily family;

  Flora(b2Vec2 spawnPosition,
        Constants::FloralFamily family = Constants::FloralFamily::Naia);
  ~Flora();

  void ready() override;
  void update() override;
  void draw() override;
  void readyBody();
  b2Vec2 getPosition() const;
};