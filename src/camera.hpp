#pragma once

#include "raylib.h"
#include "raymath.h"
#include <array>

class GameCamera {
public:
    Camera2D camera;
    Vector2 targetPosition;  // The position we want to move to
    float targetZoom;        // The zoom level we want to reach
    float smoothingFactor;   // How quickly the camera moves to target (0-1)
    float zoomSmoothingFactor; // How quickly the zoom changes (0-1)
    
    // Zoom step configuration
    static constexpr std::array<float, 6> ZOOM_LEVELS = {0.1f, 0.25f, 0.5f, 1.0f, 1.5f, 2.0f};
    static constexpr float SCROLL_THRESHOLD = 10.0f;  // How much scroll is needed to trigger a zoom step

    // Camera bounds
    Vector2 boundMin;        // Minimum allowed camera position
    Vector2 boundMax;        // Maximum allowed camera position
    bool boundsEnabled;      // Whether to enforce bounds

    GameCamera();
    void update();
    void setTarget(Vector2 target);
    void setZoom(float zoom);
    void zoomIn();   // Zoom in one step
    void zoomOut();  // Zoom out one step
    void setBounds(Vector2 min, Vector2 max);  // Set camera bounds
    void enableBounds(bool enable);            // Enable/disable bounds
    void setBoundsFromWorld(Vector2 worldPos, Vector2 worldSize);  // Set bounds based on world dimensions
}; 