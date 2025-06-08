#include "game.hpp"
#include "camera.hpp"
#include "debug_draw.hpp"
#include "imgui.h" // Need this for ImGui functions
#include "rlImGui.h"

Game::Game()
    : numEntities(0), entities2d(), entitiesGui(),
      physicsWorldId(b2_nullWorldId) {
  SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
  SetTargetFPS(60);
  InitWindow(800, 600, "Game");
  SetWindowState(FLAG_WINDOW_MAXIMIZED);
  gameCamera = new GameCamera();
  createPhysicsWorld();

  // Setup debug draw
  debugDraw = std::make_unique<GameDebugDraw>();
  debugDrawDef = debugDraw->CreateDebugDraw();

  // Enable debug draw by default
  debugDrawEnabled = true;

  TraceLog(LOG_INFO, "🔧 Debug draw setup completed: enabled=%d, context=%p",
           debugDrawEnabled, debugDrawDef.context);

  // Setup rlImGui with dark theme
  rlImGuiSetup(true);
}

Game::~Game() {
  // Cleanup rlImGui
  rlImGuiShutdown();

  delete gameCamera;
}

void Game::createPhysicsWorld() {
  b2SetLengthUnitsPerMeter(Coordinate::PPM);
  b2WorldDef worldDef = b2DefaultWorldDef();
  worldDef.gravity = (b2Vec2){0.0f, 0.0f};
  physicsWorldId = b2CreateWorld(&worldDef);
}

void Game::destroyPhysicsWorld() {
  if (b2World_IsValid(physicsWorldId)) {
    b2DestroyWorld(physicsWorldId);
    physicsWorldId = b2_nullWorldId;
  }
}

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

void Game::removeEntityDeferred(EntityType entityType, int entityId) {
  entitiesToRemove.emplace_back(entityType, entityId);
}

void Game::processDeferredRemovals() {
  for (const auto &[entityType, entityId] : entitiesToRemove) {
    removeEntity(entityType, entityId);
  }
  entitiesToRemove.clear();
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

  // Process any deferred entity removals after all updates are complete
  processDeferredRemovals();

  b2World_Step(physicsWorldId, 1.0f / 60.0f, 4);
  gameCamera->update();
}

void Game::draw() {
  BeginDrawing();
  ClearBackground(BLACK);

  BeginMode2D(gameCamera->camera);

  // Push world coordinate transformation matrix
  Coordinate::PushWorldMatrix();

  // Draw all 2D entities using world coordinates
  for (auto &[id, entity] : entities2d) {
    entity->draw();
  }

  // Draw physics debug if enabled
  if (debugDrawEnabled && b2World_IsValid(physicsWorldId)) {
    TraceLog(LOG_INFO, "🔧 Debug draw enabled, calling b2World_Draw...");

    // Check if there are any bodies in the world
    b2Counters counters = b2World_GetCounters(physicsWorldId);
    TraceLog(LOG_INFO,
             "   Physics world stats: bodies=%d, shapes=%d, contacts=%d",
             counters.bodyCount, counters.shapeCount, counters.contactCount);

    b2World_Draw(physicsWorldId, &debugDrawDef);
    TraceLog(LOG_INFO, "🔧 b2World_Draw completed");
  } else {
    static int logCount = 0;
    if (logCount < 5) {
      TraceLog(LOG_INFO, "🔧 Debug draw skipped: enabled=%d, worldValid=%d",
               debugDrawEnabled, b2World_IsValid(physicsWorldId));
      logCount++;
    }
  }

  // Pop world coordinate transformation matrix
  Coordinate::PopWorldMatrix();

  EndMode2D();

  // Start rlImGui frame
  rlImGuiBegin();

  // Draw GUI entities (which now use ImGui)
  for (auto &[id, entity] : entitiesGui) {
    entity->draw();
  }

  // Draw debug controls
  if (ImGui::Begin("Debug")) {
    if (ImGui::Checkbox("Show Physics Debug", &debugDrawEnabled)) {
      // Toggle was clicked
    }

    // Show physics world information
    ImGui::Separator();
    ImGui::Text("Physics World Info:");
    ImGui::Text("World Valid: %s",
                b2World_IsValid(physicsWorldId) ? "Yes" : "No");

    if (b2World_IsValid(physicsWorldId)) {
      b2Counters counters = b2World_GetCounters(physicsWorldId);
      ImGui::Text("Bodies: %d", counters.bodyCount);
      ImGui::Text("Shapes: %d", counters.shapeCount);
      ImGui::Text("Contacts: %d", counters.contactCount);
      ImGui::Text("Joints: %d", counters.jointCount);
      ImGui::Text("Islands: %d", counters.islandCount);
    }

    ImGui::Text("Debug Draw Enabled: %s", debugDrawEnabled ? "Yes" : "No");
    ImGui::End();
  }

  // End rlImGui frame before 2D drawing
  rlImGuiEnd();

  DrawFPS(10, 10);
  EndDrawing();
}

void Game::start() {
  while (!WindowShouldClose()) {
    update();
    draw();
  }
  CloseWindow();
}
