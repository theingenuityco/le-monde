#include "coordinate.hpp"
#include "raymath.h"

const double Coordinate::PPM = 100.0; // 100 pixels = 1 meter

// Static member initialization
Matrix Coordinate::worldToScreenMatrix = MatrixIdentity();
bool Coordinate::matrixStackActive = false;

// Legacy manual conversion functions (kept for compatibility)
Vector2 Coordinate::WorldToScreen(const b2Vec2 &worldPos) {
  return {(float)(worldPos.x * PPM), (float)(worldPos.y * PPM)};
}

b2Vec2 Coordinate::ScreenToWorld(const Vector2 &screenPos) {
  return {(float)(screenPos.x / PPM), (float)(screenPos.y / PPM)};
}

float Coordinate::WorldToScreen(float worldValue) {
  return (float)(worldValue * PPM);
}

float Coordinate::ScreenToWorld(float screenValue) {
  return (float)(screenValue / PPM);
}

// Matrix-based coordinate transformation functions
void Coordinate::PushWorldMatrix() {
  if (matrixStackActive) {
    TraceLog(LOG_WARNING,
             "World matrix already active! Call PopWorldMatrix() first.");
    return;
  }

  // Push current matrix
  rlPushMatrix();

  // Apply PPM scaling transformation
  rlScalef((float)PPM, (float)PPM, 1.0f);

  matrixStackActive = true;
}

void Coordinate::PopWorldMatrix() {
  if (!matrixStackActive) {
    TraceLog(LOG_WARNING,
             "No world matrix to pop! Call PushWorldMatrix() first.");
    return;
  }

  // Pop matrix
  rlPopMatrix();

  matrixStackActive = false;
}

// Drawing functions that work directly in world coordinates
void Coordinate::DrawRectangleWorld(b2Vec2 position, b2Vec2 size, Color color) {
  if (!matrixStackActive) {
    TraceLog(LOG_WARNING,
             "DrawRectangleWorld called without active world matrix!");
    return;
  }

  DrawRectangleV({position.x, position.y}, {size.x, size.y}, color);
}

void Coordinate::DrawTextureProWorld(Texture2D texture, Rectangle source,
                                     b2Vec2 worldPos, b2Vec2 worldSize,
                                     Vector2 origin, float rotation,
                                     Color tint) {
  if (!matrixStackActive) {
    TraceLog(LOG_WARNING,
             "DrawTextureProWorld called without active world matrix!");
    return;
  }

  Rectangle dest = {worldPos.x, worldPos.y, worldSize.x, worldSize.y};
  DrawTexturePro(texture, source, dest, origin, rotation, tint);
}

void Coordinate::DrawCircleWorld(b2Vec2 center, float radius, Color color) {
  if (!matrixStackActive) {
    TraceLog(LOG_WARNING,
             "DrawCircleWorld called without active world matrix!");
    return;
  }

  DrawCircleV({center.x, center.y}, radius, color);
}

void Coordinate::DrawLineWorld(b2Vec2 start, b2Vec2 end, float thickness,
                               Color color) {
  if (!matrixStackActive) {
    TraceLog(LOG_WARNING, "DrawLineWorld called without active world matrix!");
    return;
  }

  DrawLineEx({start.x, start.y}, {end.x, end.y}, thickness, color);
}

// Mouse/input functions in world coordinates
b2Vec2 Coordinate::GetMouseWorldPosition(Camera2D camera) {
  Vector2 mouseScreen = GetMousePosition();
  Vector2 mouseWorld = GetScreenToWorld2D(mouseScreen, camera);
  return ScreenToWorld(mouseWorld);
}

bool Coordinate::IsPointInWorldRect(b2Vec2 point, b2Vec2 rectPos,
                                    b2Vec2 rectSize) {
  return point.x >= rectPos.x && point.x <= rectPos.x + rectSize.x &&
         point.y >= rectPos.y && point.y <= rectPos.y + rectSize.y;
}
