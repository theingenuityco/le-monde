#include "game.hpp"
#include "camera.hpp"

const float Game::PPM = Coordinate::PPM; // Use the same PPM value as Coordinate
b2WorldId Game::physicsWorldId = b2_nullWorldId;

void Game::createPhysicsWorld() {
  b2SetLengthUnitsPerMeter(Coordinate::PPM);
  b2WorldDef worldDef = b2DefaultWorldDef();
  worldDef.gravity = (b2Vec2){0.0f, 0.0f};
  physicsWorldId = b2CreateWorld(&worldDef);
}

Game::Game() : numEntities(0), entities2d(), entitiesGui() {
  SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
  SetTargetFPS(120);
  gameCamera = new GameCamera();
}

Game::~Game() { delete gameCamera; }

void Game::addEntity(std::unique_ptr<Entity> entity) {
  if (entity->entityType == EntityType::Entity2D) {
    entities2d.emplace(entity->entityId, std::move(entity));
  } else if (entity->entityType == EntityType::EntityGui) {
    entitiesGui.emplace(entity->entityId, std::move(entity));
  }
}

void Game::removeEntity(EntityType entityType, int entityId) {
  if (entityType == EntityType::Entity2D) {
    entities2d.erase(entityId);
  } else if (entityType == EntityType::EntityGui) {
    entitiesGui.erase(entityId);
  }
}

void Game::update() {
  for (auto &[id, object] : entities2d) {
    if (!object->isReady) {
      object->ready();
      object->isReady = true;
    }
    object->update();
  }
  for (auto &[id, object] : entitiesGui) {
    if (!object->isReady) {
      object->ready();
      object->isReady = true;
    }
    object->update();
  }
  b2World_Step(physicsWorldId, 1.0f / 60.0f, 4);
  gameCamera->update();
}

void Game::draw() {
  BeginDrawing();
  ClearBackground(BLACK);
  BeginMode2D(gameCamera->camera);
  for (auto &[id, entity] : entities2d) {
    entity->draw();
  }
  EndMode2D();
  for (auto &[id, entity] : entitiesGui) {
    entity->draw();
  }
  DrawFPS(10, 10);
  EndDrawing();
}

void Game::start() {
  InitWindow(800, 600, "Game");
  SetWindowState(FLAG_WINDOW_MAXIMIZED);
  while (!WindowShouldClose()) {
    update();
    draw();
  }
  CloseWindow();
}
