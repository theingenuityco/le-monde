#include "debug_draw.hpp"
#include "coordinate.hpp"
#include <cmath>

#ifndef PI
#define PI 3.14159265359f
#endif

void GameDebugDraw::DrawPolygon(const b2Vec2 *vertices, int32_t vertexCount,
                                b2HexColor color, void *context) {
  TraceLog(LOG_INFO, "🎨 DrawPolygon called: vertexCount=%d, color=0x%X",
           vertexCount, color);

  // Draw using world coordinates directly
  for (int32_t i = 0; i < vertexCount; i++) {
    b2Vec2 start = vertices[i];
    b2Vec2 end = vertices[(i + 1) % vertexCount];

    if (i == 0) {
      TraceLog(LOG_INFO, "   First vertex: world(%.2f,%.2f)", vertices[i].x,
               vertices[i].y);
    }

    Coordinate::DrawLineWorld(start, end, 1.0f / Coordinate::PPM,
                              B2ToRaylibColor(color));
  }
}

void GameDebugDraw::DrawSolidPolygon(b2Transform transform,
                                     const b2Vec2 *vertices,
                                     int32_t vertexCount, float radius,
                                     b2HexColor color, void *context) {
  TraceLog(
      LOG_INFO,
      "🎨 DrawSolidPolygon called: vertexCount=%d, radius=%.2f, color=0x%X",
      vertexCount, radius, color);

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
  TraceLog(LOG_INFO,
           "🎨 DrawCircle called: center(%.2f,%.2f), radius=%.2f, color=0x%X",
           center.x, center.y, radius, color);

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

    Coordinate::DrawLineWorld(p1, p2, 1.0f / Coordinate::PPM,
                              B2ToRaylibColor(color));
  }
}

void GameDebugDraw::DrawSolidCircle(b2Transform transform, float radius,
                                    b2HexColor color, void *context) {
  TraceLog(LOG_INFO,
           "🎨 DrawSolidCircle called: pos(%.2f,%.2f), radius=%.2f, color=0x%X",
           transform.p.x, transform.p.y, radius, color);

  // For now, just draw the outline
  DrawCircle(transform.p, radius, color, context);
}

void GameDebugDraw::DrawPoint(b2Vec2 p, float size, b2HexColor color,
                              void *context) {
  TraceLog(LOG_INFO,
           "🎨 DrawPoint called: pos(%.2f,%.2f), size=%.2f, color=0x%X", p.x,
           p.y, size, color);

  Coordinate::DrawCircleWorld(p, size, B2ToRaylibColor(color));
}

void GameDebugDraw::DrawSegment(b2Vec2 p1, b2Vec2 p2, b2HexColor color,
                                void *context) {
  TraceLog(LOG_INFO,
           "🎨 DrawSegment called: p1(%.2f,%.2f), p2(%.2f,%.2f), color=0x%X",
           p1.x, p1.y, p2.x, p2.y, color);

  Coordinate::DrawLineWorld(p1, p2, 1.0f / Coordinate::PPM,
                            B2ToRaylibColor(color));
}

void GameDebugDraw::DrawTransform(b2Transform xf, void *context) {
  TraceLog(LOG_INFO, "🎨 DrawTransform called: pos(%.2f,%.2f)", xf.p.x, xf.p.y);

  const float axisScale = 0.4f;

  // Draw X axis in red
  b2Vec2 p2 = b2Add(xf.p, b2RotateVector(xf.q, {axisScale, 0.0f}));
  Coordinate::DrawLineWorld(xf.p, p2, 2.0f / Coordinate::PPM, RED);

  // Draw Y axis in green
  p2 = b2Add(xf.p, b2RotateVector(xf.q, {0.0f, axisScale}));
  Coordinate::DrawLineWorld(xf.p, p2, 2.0f / Coordinate::PPM, GREEN);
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
