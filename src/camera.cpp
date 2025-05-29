#include "camera.hpp"

GameCamera::GameCamera() {
    camera = {0};
    camera.target = (Vector2){300, 300};  // Center of the world
    targetPosition = camera.target;        // Initialize target position
    camera.offset = (Vector2){400, 300};  // Center of the screen
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
    targetZoom = camera.zoom;             // Initialize target zoom
    smoothingFactor = 0.1f;               // Adjust this value to change smoothing (0.1 = smooth, 1.0 = instant)
    zoomSmoothingFactor = 0.15f;          // Slightly faster zoom smoothing than position
}

void GameCamera::zoomIn() {
    // Find the next zoom level
    for (size_t i = 0; i < ZOOM_LEVELS.size() - 1; i++) {
        if (targetZoom >= ZOOM_LEVELS[i] && targetZoom < ZOOM_LEVELS[i + 1]) {
            targetZoom = ZOOM_LEVELS[i + 1];
            return;
        }
    }
}

void GameCamera::zoomOut() {
    // Find the previous zoom level
    for (size_t i = 1; i < ZOOM_LEVELS.size(); i++) {
        if (targetZoom <= ZOOM_LEVELS[i] && targetZoom > ZOOM_LEVELS[i - 1]) {
            targetZoom = ZOOM_LEVELS[i - 1];
            return;
        }
    }
}

void GameCamera::update() {
    // Update camera offset when window is resized
    if (IsWindowResized()) {
        camera.offset = (Vector2){GetScreenWidth()/2.0f, GetScreenHeight()/2.0f};
    }

    // Edge panning
    float edgePanSpeed = 400.0f * GetFrameTime();  // Speed in pixels per second
    float edgeThreshold = 20.0f;  // Distance from edge in pixels to trigger panning
    Vector2 mousePos = GetMousePosition();
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    // Only apply edge panning if mouse is within screen bounds
    if (mousePos.x >= 0 && mousePos.x <= screenWidth && 
        mousePos.y >= 0 && mousePos.y <= screenHeight) {
        // Horizontal edge panning
        if (mousePos.x < edgeThreshold) {
            targetPosition.x -= edgePanSpeed;
        } else if (mousePos.x > screenWidth - edgeThreshold) {
            targetPosition.x += edgePanSpeed;
        }

        // Vertical edge panning
        if (mousePos.y < edgeThreshold) {
            targetPosition.y -= edgePanSpeed;
        } else if (mousePos.y > screenHeight - edgeThreshold) {
            targetPosition.y += edgePanSpeed;
        }
    }

    // Pan camera with arrow keys
    float panSpeed = 500.0f * GetFrameTime();  // Speed in pixels per second
    if (IsKeyDown(KEY_RIGHT)) targetPosition.x += panSpeed;
    if (IsKeyDown(KEY_LEFT)) targetPosition.x -= panSpeed;
    if (IsKeyDown(KEY_DOWN)) targetPosition.y += panSpeed;
    if (IsKeyDown(KEY_UP)) targetPosition.y -= panSpeed;

    // Apply smoothing to camera movement
    camera.target = Vector2Lerp(camera.target, targetPosition, smoothingFactor);

    // Zoom based on mouse wheel with reduced sensitivity
    static float scrollAccumulator = 0.0f;
    float wheel = GetMouseWheelMove();
    if (wheel != 0) {
        scrollAccumulator += wheel;
        if (scrollAccumulator >= SCROLL_THRESHOLD) {
            zoomIn();
            scrollAccumulator = 0.0f;
        } else if (scrollAccumulator <= -SCROLL_THRESHOLD) {
            zoomOut();
            scrollAccumulator = 0.0f;
        }
    }

    // Apply smoothing to zoom
    camera.zoom = Lerp(camera.zoom, targetZoom, zoomSmoothingFactor);

    // Adjust camera target to keep mouse position fixed during zoom
    if (camera.zoom != targetZoom) {
        Vector2 mouseScreenPos = GetMousePosition();
        Vector2 mouseWorldPos = GetScreenToWorld2D(mouseScreenPos, camera);
        Vector2 newMouseWorldPos = GetScreenToWorld2D(mouseScreenPos, camera);
        Vector2 mouseDelta = Vector2Subtract(mouseWorldPos, newMouseWorldPos);
        targetPosition = Vector2Add(targetPosition, mouseDelta);
    }
}

void GameCamera::setTarget(Vector2 target) {
    targetPosition = target;
}

void GameCamera::setZoom(float zoom) {
    // Find the closest zoom level
    float minDiff = std::numeric_limits<float>::max();
    for (float level : ZOOM_LEVELS) {
        float diff = std::abs(zoom - level);
        if (diff < minDiff) {
            minDiff = diff;
            targetZoom = level;
        }
    }
} 