#include "game.hpp"
#include "raylib.h"

Game::Game() : numObjects(0), objects() {}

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
}

void Game::draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    for (auto& [id, object] : objects) {
        object->draw();
    }
    EndDrawing();
}

void Game::start() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(800, 600, "Game");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        update();
        draw();
    }
    CloseWindow();
}


