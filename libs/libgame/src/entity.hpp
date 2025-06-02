#pragma once

class Entity {
public:
  int entityId;
  bool isReady = false;
  virtual void ready() = 0;
  virtual void update() = 0;
  virtual void draw() = 0;
  virtual ~Entity() = default;
};
