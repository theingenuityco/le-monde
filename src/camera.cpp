#include "camera.hpp"

GameCamera::GameCamera() {
    camera = {0};
    camera.target = (Vector2){300, 300};  // Center of the world
    camera.offset = (Vector2){400, 300};  // Center of the screen
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
}

void GameCamera::update() {
    // Zoom based on mouse wheel
    float wheel = GetMouseWheelMove();
    if (wheel != 0) {
        // Get the world point that is under the mouse
        Vector2 mouseWorldPos = GetScreenToWorld2D(GetMousePosition(), camera);

        // Calculate the difference between the current target and mouse world position
        Vector2 targetDiff = Vector2Subtract(camera.target, mouseWorldPos);

        // Zoom increment
        // Uses log scaling to provide consistent zoom speed
        float scale = 0.2f*wheel;
        float newZoom = Clamp(expf(logf(camera.zoom)+scale), 0.125f, 64.0f);
        
        // Calculate how much the zoom changed
        float zoomFactor = newZoom / camera.zoom;
        
        // Scale the target difference by the zoom factor
        targetDiff = Vector2Scale(targetDiff, zoomFactor);
        
        // Update the target to maintain the same relative position
        camera.target = Vector2Add(mouseWorldPos, targetDiff);
        
        // Update the zoom
        camera.zoom = newZoom;
    }
}

void GameCamera::setTarget(Vector2 target) {
    camera.target = target;
}

void GameCamera::setZoom(float zoom) {
    camera.zoom = zoom;
} 