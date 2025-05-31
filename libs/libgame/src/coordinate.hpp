#pragma once

#include "raylib.h"

class Coordinate {
public:
  static const float PPM; // Pixels Per Meter - conversion factor between screen
                          // space and world space (100 pixels = 1 meter)

  static Vector2 WorldToScreen(const Vector2 &worldPos) {
    return {worldPos.x * PPM, worldPos.y * PPM};
  }

  static Vector2 ScreenToWorld(const Vector2 &screenPos) {
    return {screenPos.x / PPM, screenPos.y / PPM};
  }

  static float WorldToScreen(float worldValue) { return worldValue * PPM; }

  static float ScreenToWorld(float screenValue) { return screenValue / PPM; }
};