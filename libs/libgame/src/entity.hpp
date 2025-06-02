#pragma once

enum class EntityType {
  Entity2D,
  EntityGui,
};

class Entity {
public:
  static int entityIdCounter;
  const EntityType entityType;
  const int entityId;
  bool isReady = false;
  virtual void ready() = 0;
  virtual void update() = 0;
  virtual void draw() = 0;
  Entity(EntityType entityType);
  virtual ~Entity() = default;
};
