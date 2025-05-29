#include "game.hpp"

Game::Game() : numObjects(0), objects() {

    SetConfigFlags(FLAG_MSAA_4X_HINT);

    camera = {0};
    camera.target = (Vector2){300, 300};  // Center of the world
    camera.offset = (Vector2){400, 300};  // Center of the screen
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
    SetTargetFPS(120);

}

void Game::addObject(std::unique_ptr<Object> object) {
    object->objectId = numObjects++;
    objects.emplace(object->objectId, std::move(object));
}
    
void Game::removeObject(int objectId) {
    objects.erase(objectId);
}

void Game::update() {
    for (auto& [id, object] : objects) {
        object->update();
    }   
    updateCamera();
}

void Game::updateCamera() {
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

void Game::draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    BeginMode2D(camera);
    for (auto& [id, object] : objects) {
        object->draw();
    }
    DrawFPS(10, 10);
    EndMode2D();
    EndDrawing();
}

void Game::start() {
    InitWindow(800, 600, "Game");
    while (!WindowShouldClose()) {
        update();
        draw();
    }
    CloseWindow();
}


