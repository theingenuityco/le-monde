#include "game.hpp"

Game::Game() : numObjects(0), objects() {
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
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
    gameCamera.update();
}

void Game::draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    BeginMode2D(gameCamera.camera);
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


