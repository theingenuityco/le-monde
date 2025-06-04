#pragma once

#include "box2d/box2d.h"
#include "entity.hpp"
#include "raylib.h"
#include <noise/noise.h>

enum class TileType { GRASS, DIRT, STONE, WATER, SAND, MUD };

class Tile : public Entity {
public:
  TileType tileType;
  b2Vec2 worldPosition; // World position of the tile's bottom-left corner
  b2Vec2 gridPosition;  // Grid coordinates (x, y indices)
  float height;         // Height for 3D-like effect or collision
  Color tileColor;
  bool hasCollision;

  // Noise-based variations
  float noiseValue;
  float moistureLevel;
  float temperatureLevel;

  Tile(TileType type, b2Vec2 worldPos, b2Vec2 gridPos);

  void ready() override;
  void update() override;
  void draw() override;

  // Utility methods
  bool containsWorldPoint(b2Vec2 worldPoint) const;
  b2Vec2 getCenter() const;
  Color getTileColor() const;

private:
  void generateTileProperties();
  void calculateNoise();
};