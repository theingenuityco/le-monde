#pragma once

#include "game.hpp"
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

  // Constants for zoom control - relative to base zoom (1/PPM)
  static float MIN_ZOOM;                     // 10x zoomed out from base
  static float MAX_ZOOM;                     // 10x zoomed in from base
  static constexpr float ZOOM_SPEED = 0.03f; // Relative zoom speed
};