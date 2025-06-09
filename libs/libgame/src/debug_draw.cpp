#include "debug_draw.hpp"
#include "coordinate.hpp"
#include <cmath>

#ifndef PI
#define PI 3.14159265359f
#endif

void GameDebugDraw::DrawPolygon(const b2Vec2 *vertices, int32_t vertexCount,
                                b2HexColor color, void *context) {
  // Draw using world coordinates directly
  for (int32_t i = 0; i < vertexCount; i++) {
    b2Vec2 start = vertices[i];
    b2Vec2 end = vertices[(i + 1) % vertexCount];

    Coordinate::DrawLineWorld(start, end, 0.01f, B2ToRaylibColor(color));
  }
}

void GameDebugDraw::DrawSolidPolygon(b2Transform transform,
                                     const b2Vec2 *vertices,
                                     int32_t vertexCount, float radius,
                                     b2HexColor color, void *context) {
  // Transform vertices to world coordinates
  b2Vec2 worldVertices[20]; // Max vertices in Box2D is usually less than 20
  for (int32_t i = 0; i < vertexCount; i++) {
    worldVertices[i] = b2TransformPoint(transform, vertices[i]);
  }

  // Note: For filled polygons, we'll need to use a different approach
  // since Raylib's drawing functions are designed for screen coordinates
  // For now, just draw the outline
  DrawPolygon(worldVertices, vertexCount, color, context);
}

void GameDebugDraw::DrawCircle(b2Vec2 center, float radius, b2HexColor color,
                               void *context) {
  // Draw circle outline in world coordinates
  // Note: We need to draw this as line segments since rlgl circle functions
  // don't work well with non-uniform scaling
  const int segments = 32;
  for (int i = 0; i < segments; i++) {
    float angle1 = (2.0f * PI * i) / segments;
    float angle2 = (2.0f * PI * (i + 1)) / segments;

    b2Vec2 p1 = {center.x + cos(angle1) * radius,
                 center.y + sin(angle1) * radius};
    b2Vec2 p2 = {center.x + cos(angle2) * radius,
                 center.y + sin(angle2) * radius};

    Coordinate::DrawLineWorld(p1, p2, 0.01f, B2ToRaylibColor(color));
  }
}

void GameDebugDraw::DrawSolidCircle(b2Transform transform, float radius,
                                    b2HexColor color, void *context) {
  // For now, just draw the outline
  DrawCircle(transform.p, radius, color, context);
}

void GameDebugDraw::DrawPoint(b2Vec2 p, float size, b2HexColor color,
                              void *context) {
  Coordinate::DrawCircleWorld(p, size, B2ToRaylibColor(color));
}

void GameDebugDraw::DrawSegment(b2Vec2 p1, b2Vec2 p2, b2HexColor color,
                                void *context) {
  Coordinate::DrawLineWorld(p1, p2, 0.01f, B2ToRaylibColor(color));
}

void GameDebugDraw::DrawTransform(b2Transform xf, void *context) {
  const float axisScale = 0.4f;

  // Draw X axis in red
  b2Vec2 p2 = b2Add(xf.p, b2RotateVector(xf.q, {axisScale, 0.0f}));
  Coordinate::DrawLineWorld(xf.p, p2, 0.02f, RED);

  // Draw Y axis in green
  p2 = b2Add(xf.p, b2RotateVector(xf.q, {0.0f, axisScale}));
  Coordinate::DrawLineWorld(xf.p, p2, 0.02f, GREEN);
}

b2DebugDraw GameDebugDraw::CreateDebugDraw() {
  TraceLog(LOG_INFO,
           "🔧 Creating debug draw with flags: shapes=%d, joints=%d, AABBs=%d, "
           "centerOfMass=%d",
           drawShapes, drawJoints, drawAABBs, drawCenterOfMass);

  b2DebugDraw debugDraw = b2DefaultDebugDraw();
  debugDraw.context = this;
  debugDraw.DrawPolygonFcn = DrawPolygon;
  debugDraw.DrawSolidPolygonFcn = DrawSolidPolygon;
  debugDraw.DrawCircleFcn = DrawCircle;
  debugDraw.DrawSolidCircleFcn = DrawSolidCircle;
  debugDraw.DrawPointFcn = DrawPoint;
  debugDraw.DrawSegmentFcn = DrawSegment;
  debugDraw.DrawTransformFcn = DrawTransform;

  // CRITICAL: Set the debug draw flags to enable rendering!
  debugDraw.drawShapes = drawShapes;
  debugDraw.drawJoints = drawJoints;
  debugDraw.drawBounds = drawAABBs;
  debugDraw.drawMass = drawCenterOfMass;
  debugDraw.drawContacts = drawContactPoints;

  TraceLog(LOG_INFO,
           "🔧 Debug draw flags set: shapes=%d, joints=%d, bounds=%d, mass=%d, "
           "contacts=%d",
           debugDraw.drawShapes, debugDraw.drawJoints, debugDraw.drawBounds,
           debugDraw.drawMass, debugDraw.drawContacts);

  return debugDraw;
}
