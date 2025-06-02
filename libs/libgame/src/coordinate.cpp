#include "coordinate.hpp"

const double Coordinate::PPM = 100.0; // 100 pixels = 1 meter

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
