#pragma once

#include "box2d/box2d.h"
#include "raylib.h"
#include "rlgl.h"

class Coordinate {
public:
  /// Pixels Per Meter - conversion factor between screen space and world space
  /// (100 pixels = 1 meter)
  static const double PPM;

  // Legacy manual conversion functions (kept for compatibility)
  static Vector2 WorldToScreen(const b2Vec2 &worldPos);
  static b2Vec2 ScreenToWorld(const Vector2 &screenPos);
  static float WorldToScreen(float worldValue);
  static float ScreenToWorld(float screenValue);

  // Matrix-based coordinate transformation functions
  static void PushWorldMatrix();
  static void PopWorldMatrix();

  // Drawing functions that work directly in world coordinates
  static void DrawRectangleWorld(b2Vec2 position, b2Vec2 size, Color color);
  static void DrawTextureProWorld(Texture2D texture, Rectangle source,
                                  b2Vec2 worldPos, b2Vec2 worldSize,
                                  Vector2 origin, float rotation, Color tint);
  static void DrawCircleWorld(b2Vec2 center, float radius, Color color);
  static void DrawLineWorld(b2Vec2 start, b2Vec2 end, float thickness,
                            Color color);

  // Mouse/input functions in world coordinates
  static b2Vec2 GetMouseWorldPosition(Camera2D camera);
  static bool IsPointInWorldRect(b2Vec2 point, b2Vec2 rectPos, b2Vec2 rectSize);

private:
  static Matrix worldToScreenMatrix;
  static bool matrixStackActive;
};
