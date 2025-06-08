#include "background.hpp"
#include "camera.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp"
#include "raylib.h"
#include "rlgl.h"

Background::Background() : Entity(EntityType::Entity2D) {
  // Initialize libnoise Perlin generator
  noiseGenerator.SetSeed(12345);
  noiseGenerator.SetFrequency(1.0);
  noiseGenerator.SetPersistence(0.5);
  noiseGenerator.SetLacunarity(2.0);
  noiseGenerator.SetOctaveCount(4);
}

void Background::ready() {}

void Background::update() {}

void Background::drawBaseBackground() {
  // For infinite worlds, fill the entire screen with background color
  Color backgroundColor = {40, 45, 50, 255}; // Dark blue-gray
  DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), backgroundColor);
}

void Background::drawPatterns() {
  // Get camera information for infinite world rendering
  Game &game = Game::getInstance();
  GameCamera *camera = game.gameCamera;

  if (!camera)
    return;

  // Patterns removed for cleaner background
  // All procedural pattern generation code has been removed
  // Only the base background color will be visible
}

void Background::drawDebugGrid() {
  // Get camera information for infinite world grid
  Game &game = Game::getInstance();
  GameCamera *camera = game.gameCamera;

  if (!camera)
    return;

  // Calculate camera world position and view area
  Vector2 screenTarget = camera->camera.target;
  float zoom = camera->camera.zoom;

  // SAFETY: Prevent division by extremely small zoom values
  const float MIN_SAFE_ZOOM = 0.0001f;
  if (zoom < MIN_SAFE_ZOOM) {
    zoom = MIN_SAFE_ZOOM;
  }

  // Convert screen coordinates to world coordinates
  b2Vec2 cameraWorldPos = {
      static_cast<float>((screenTarget.x) / Coordinate::PPM),
      static_cast<float>((screenTarget.y) / Coordinate::PPM)};

  // Calculate view size in world units
  b2Vec2 viewSize = {
      static_cast<float>((GetScreenWidth() / zoom) / Coordinate::PPM),
      static_cast<float>((GetScreenHeight() / zoom) / Coordinate::PPM)};

  // Calculate visible world area
  b2Vec2 worldMin = {cameraWorldPos.x - viewSize.x / 2,
                     cameraWorldPos.y - viewSize.y / 2};
  b2Vec2 worldMax = {cameraWorldPos.x + viewSize.x / 2,
                     cameraWorldPos.y + viewSize.y / 2};

  // Draw grid lines every 100 world units
  float gridSpacing = 100.0f;
  float lineThickness = 0.5f; // Line thickness in world units
  Color gridColor = LIGHTGRAY;

  // Draw vertical lines
  int startGridX = (int)(worldMin.x / gridSpacing) - 1;
  int endGridX = (int)(worldMax.x / gridSpacing) + 1;

  for (int gridX = startGridX; gridX <= endGridX; gridX++) {
    float worldX = gridX * gridSpacing;
    b2Vec2 lineStart = {worldX, worldMin.y};
    b2Vec2 lineEnd = {worldX, worldMax.y};
    Coordinate::DrawLineWorld(lineStart, lineEnd, lineThickness, gridColor);
  }

  // Draw horizontal lines
  int startGridY = (int)(worldMin.y / gridSpacing) - 1;
  int endGridY = (int)(worldMax.y / gridSpacing) + 1;

  for (int gridY = startGridY; gridY <= endGridY; gridY++) {
    float worldY = gridY * gridSpacing;
    b2Vec2 lineStart = {worldMin.x, worldY};
    b2Vec2 lineEnd = {worldMax.x, worldY};
    Coordinate::DrawLineWorld(lineStart, lineEnd, lineThickness, gridColor);
  }
}

void Background::draw() {
  // Draw base background
  drawBaseBackground();

  // Draw static patterns
  drawPatterns();

  // Draw debug grid (only if enabled)
  if (showDebugGrid) {
    drawDebugGrid();
  }
}
