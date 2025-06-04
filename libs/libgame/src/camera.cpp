#include "camera.hpp"
#include "coordinate.hpp"
#include "imgui.h"

float GameCamera::MIN_ZOOM =
    1.0f / Coordinate::PPM; // INCREASED from 0.5f - Prevent excessive zoom out
                            // to reduce chunk loading
float GameCamera::MAX_ZOOM = 10.0f / Coordinate::PPM; // 10x zoomed in from base

GameCamera::GameCamera() {
  camera = {0};
  camera.target = (Vector2){0, 0};
  targetPosition = camera.target;
  camera.offset = (Vector2){400, 300};
  camera.rotation = 0.0f;

  // Set initial zoom to match PPM scale (1 meter = PPM pixels)
  camera.zoom = 1.0f / Coordinate::PPM;
  targetZoom = camera.zoom;

  smoothingFactor = 0.1f;
  zoomSmoothingFactor = 0.15f;
  invertedZoom = true;

  SetGesturesEnabled(0xFF);
}

void GameCamera::update() {
  // Update camera offset on window resize or first frame
  static bool firstFrame = true;
  if (firstFrame || IsWindowResized()) {
    camera.offset =
        (Vector2){GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};
    firstFrame = false;
  }

  // Check if ImGui wants to capture mouse input
  ImGuiIO &io = ImGui::GetIO();

  // Only process mouse drag if ImGui is not capturing the mouse
  if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && !io.WantCaptureMouse) {
    Vector2 mouseDelta = GetMouseDelta();
    // Convert screen delta to world delta by dividing by current zoom
    Vector2 worldDelta = Vector2Scale(mouseDelta, 1.0f / camera.zoom);
    targetPosition = Vector2Subtract(targetPosition, worldDelta);
  }

  camera.target = Vector2Lerp(camera.target, targetPosition, smoothingFactor);

  // Only process mouse wheel if ImGui is not capturing the mouse
  float wheel = GetMouseWheelMove();
  if (wheel != 0 && !io.WantCaptureMouse) {
    Vector2 mouseScreenPos = GetMousePosition();
    Vector2 mouseWorldPos = GetScreenToWorld2D(mouseScreenPos, camera);

    float zoomFactor =
        (wheel > 0) != invertedZoom ? (1.0f + ZOOM_SPEED) : (1.0f - ZOOM_SPEED);
    float newZoom = Clamp(targetZoom * zoomFactor, MIN_ZOOM, MAX_ZOOM);
    float zoomRatio = newZoom / targetZoom;

    // Calculate and apply offset to keep mouse point fixed during zoom
    Vector2 mouseOffset = Vector2Subtract(mouseWorldPos, targetPosition);
    mouseOffset = Vector2Scale(mouseOffset, zoomRatio - 1.0f);
    targetPosition = Vector2Add(targetPosition, mouseOffset);

    targetZoom = newZoom;
  }

  camera.zoom = Lerp(camera.zoom, targetZoom, zoomSmoothingFactor);
}

void GameCamera::setTarget(Vector2 target) {
  // Convert world position to screen position
  targetPosition = target;
}

void GameCamera::setZoom(float zoom) {
  targetZoom = Clamp(zoom, MIN_ZOOM, MAX_ZOOM);
}

void GameCamera::zoomIn() {
  targetZoom = Clamp(targetZoom * (1.0f + ZOOM_SPEED), MIN_ZOOM, MAX_ZOOM);
}

void GameCamera::zoomOut() {
  targetZoom = Clamp(targetZoom * (1.0f - ZOOM_SPEED), MIN_ZOOM, MAX_ZOOM);
}

void GameCamera::toggleZoomDirection() { invertedZoom = !invertedZoom; }