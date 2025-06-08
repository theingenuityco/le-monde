#pragma once

#include "box2d/box2d.h"
#include "raylib.h"

// Color conversion functions
inline Color B2ToRaylibColor(b2HexColor color) {
  return {(unsigned char)((color >> 16) & 0xFF),
          (unsigned char)((color >> 8) & 0xFF), (unsigned char)(color & 0xFF),
          255};
}

struct GameDebugDraw {
  // Debug draw flags
  bool drawShapes{true};
  bool drawJoints{true};
  bool drawAABBs{true};
  bool drawCenterOfMass{true};
  bool drawContactPoints{true};

  // Colors for different debug elements
  b2HexColor shapeColor{b2_colorGreen};
  b2HexColor jointColor{b2_colorBlue};
  b2HexColor aabbColor{b2_colorSkyBlue};
  b2HexColor centerOfMassColor{b2_colorYellow};
  b2HexColor contactPointColor{b2_colorRed};

  // Create the debug draw struct with our callbacks
  b2DebugDraw CreateDebugDraw();

private:
  // The actual debug draw callbacks
  static void DrawPolygon(const b2Vec2 *vertices, int32_t vertexCount,
                          b2HexColor color, void *context);
  static void DrawSolidPolygon(b2Transform transform, const b2Vec2 *vertices,
                               int32_t vertexCount, float radius,
                               b2HexColor color, void *context);
  static void DrawCircle(b2Vec2 center, float radius, b2HexColor color,
                         void *context);
  static void DrawSolidCircle(b2Transform transform, float radius,
                              b2HexColor color, void *context);
  static void DrawSegment(b2Vec2 p1, b2Vec2 p2, b2HexColor color,
                          void *context);
  static void DrawTransform(b2Transform xf, void *context);
  static void DrawPoint(b2Vec2 p, float size, b2HexColor color, void *context);
};