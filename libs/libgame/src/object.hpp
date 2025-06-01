#pragma once

class Object {
public:
  int objectId;
  bool isReady = false;
  virtual void ready() = 0;
  virtual void update() = 0;
  virtual void draw() = 0;
  virtual ~Object() = default;
};
