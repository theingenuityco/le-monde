#pragma once

#include "box2d/box2d.h"
#include "raylib.h"

class Coordinate {
public:
  /// Pixels Per Meter - conversion factor between screen space and world space
  /// (100 pixels = 1 meter)
  static const double PPM;

  static Vector2 WorldToScreen(const b2Vec2 &worldPos);

  static b2Vec2 ScreenToWorld(const Vector2 &screenPos);

  static float WorldToScreen(float worldValue);

  static float ScreenToWorld(float screenValue);
};
