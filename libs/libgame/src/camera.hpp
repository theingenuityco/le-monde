#pragma once

#include "raylib.h"
#include "raymath.h"

class GameCamera {
public:
  GameCamera();

  void update();
  void setTarget(Vector2 target);
  void setZoom(float zoom);
  void zoomIn();  // Zoom in one step
  void zoomOut(); // Zoom out one step
  void toggleZoomDirection();

  Camera2D camera;
  Vector2 targetPosition;
  float targetZoom;
  float smoothingFactor;
  float zoomSmoothingFactor;
  bool invertedZoom;

  // Constants for zoom control
  static constexpr float MIN_ZOOM = 0.1f;
  static constexpr float MAX_ZOOM = 10.0f;
  static constexpr float ZOOM_SPEED = 0.05f;
};