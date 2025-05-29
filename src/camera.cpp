#include "camera.hpp"

GameCamera::GameCamera() {
    camera = {0};
    camera.target = (Vector2){0, 0};      // Will be set to world center when bounds are set
    targetPosition = camera.target;        // Initialize target position
    camera.offset = (Vector2){400, 300};  // Initial offset (will be updated on first update)
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
    targetZoom = camera.zoom;             // Initialize target zoom
    smoothingFactor = 0.1f;               // Adjust this value to change smoothing (0.1 = smooth, 1.0 = instant)
    zoomSmoothingFactor = 0.15f;          // Slightly faster zoom smoothing than position
    
    // Initialize bounds
    boundMin = (Vector2){0, 0};
    boundMax = (Vector2){0, 0};
    boundsEnabled = false;
}

void GameCamera::setBounds(Vector2 min, Vector2 max) {
    boundMin = min;
    boundMax = max;
}

void GameCamera::enableBounds(bool enable) {
    boundsEnabled = enable;
}

void GameCamera::setBoundsFromWorld(Vector2 worldPos, Vector2 worldSize) {
    // Calculate world center
    Vector2 worldCenter = {
        worldPos.x + worldSize.x / 2,
        worldPos.y + worldSize.y / 2
    };

    // Get current screen size and adjust for zoom
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();
    float effectiveWidth = screenWidth / camera.zoom;
    float effectiveHeight = screenHeight / camera.zoom;

    // Set bounds based on screen size and zoom
    Vector2 min = worldPos;
    Vector2 max = {worldPos.x + worldSize.x, worldPos.y + worldSize.y};

    // If world is smaller than effective screen size on either axis, center it
    if (worldSize.x < effectiveWidth) {
        min.x = worldCenter.x - effectiveWidth/2;
        max.x = worldCenter.x + effectiveWidth/2;
    }
    if (worldSize.y < effectiveHeight) {
        min.y = worldCenter.y - effectiveHeight/2;
        max.y = worldCenter.y + effectiveHeight/2;
    }

    setBounds(min, max);
    
    // Set camera to look at world center
    camera.target = worldCenter;
    targetPosition = worldCenter;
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
    // Update camera offset when window is resized or on first frame
    static bool firstFrame = true;
    if (firstFrame || IsWindowResized()) {
        camera.offset = (Vector2){GetScreenWidth()/2.0f, GetScreenHeight()/2.0f};
        firstFrame = false;
        
        // If bounds are enabled, recalculate them based on new screen size
        if (boundsEnabled) {
            // Calculate world size from current bounds
            Vector2 worldSize = {
                boundMax.x - boundMin.x,
                boundMax.y - boundMin.y
            };
            // Recalculate bounds with new screen size
            setBoundsFromWorld(boundMin, worldSize);
        }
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

    // Apply bounds if enabled
    if (boundsEnabled) {
        // Calculate the visible area based on current zoom
        float visibleWidth = GetScreenWidth() / camera.zoom;
        float visibleHeight = GetScreenHeight() / camera.zoom;
        
        // Calculate the minimum and maximum positions that keep the bounds visible
        float minX = boundMin.x + visibleWidth/2;
        float maxX = boundMax.x - visibleWidth/2;
        float minY = boundMin.y + visibleHeight/2;
        float maxY = boundMax.y - visibleHeight/2;
        
        // If world is smaller than screen, lock to center
        if (boundMax.x - boundMin.x < visibleWidth) {
            float center = (boundMin.x + boundMax.x) / 2;
            minX = center - visibleWidth/2;
            maxX = center + visibleWidth/2;
        }
        if (boundMax.y - boundMin.y < visibleHeight) {
            float center = (boundMin.y + boundMax.y) / 2;
            minY = center - visibleHeight/2;
            maxY = center + visibleHeight/2;
        }
        
        // Clamp the target position within bounds
        targetPosition.x = Clamp(targetPosition.x, minX, maxX);
        targetPosition.y = Clamp(targetPosition.y, minY, maxY);
    }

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
            // Recalculate bounds after zoom change
            if (boundsEnabled) {
                Vector2 worldSize = {
                    boundMax.x - boundMin.x,
                    boundMax.y - boundMin.y
                };
                setBoundsFromWorld(boundMin, worldSize);
            }
        } else if (scrollAccumulator <= -SCROLL_THRESHOLD) {
            zoomOut();
            scrollAccumulator = 0.0f;
            // Recalculate bounds after zoom change
            if (boundsEnabled) {
                Vector2 worldSize = {
                    boundMax.x - boundMin.x,
                    boundMax.y - boundMin.y
                };
                setBoundsFromWorld(boundMin, worldSize);
            }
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