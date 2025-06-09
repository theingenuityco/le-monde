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

  // Constants for zoom control for matrix coordinate system
  static float MIN_ZOOM;                     // Minimum zoom level
  static float MAX_ZOOM;                     // Maximum zoom level
  static constexpr float ZOOM_SPEED = 0.03f; // Zoom speed per wheel step
};