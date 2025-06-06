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

  // Calculate view size in world units based on screen size and zoom
  b2Vec2 viewSize = {
      static_cast<float>((GetScreenWidth() / zoom) / Coordinate::PPM),
      static_cast<float>((GetScreenHeight() / zoom) / Coordinate::PPM)};

  // Calculate visible world area
  b2Vec2 worldMin = {cameraWorldPos.x - viewSize.x / 2,
                     cameraWorldPos.y - viewSize.y / 2};
  b2Vec2 worldMax = {cameraWorldPos.x + viewSize.x / 2,
                     cameraWorldPos.y + viewSize.y / 2};

  // Add some padding to ensure seamless coverage
  float padding = 200.0f;
  worldMin.x -= padding;
  worldMin.y -= padding;
  worldMax.x += padding;
  worldMax.y += padding;

  // 1. Background particles with noise-based positioning
  Color backgroundParticles = {30, 35, 40, 180};
  int particleSpacing = 50; // particles every 50 world units

  for (int gridX = (int)(worldMin.x / particleSpacing);
       gridX <= (int)(worldMax.x / particleSpacing); gridX++) {
    for (int gridY = (int)(worldMin.y / particleSpacing);
         gridY <= (int)(worldMax.y / particleSpacing); gridY++) {
      float baseX = gridX * particleSpacing;
      float baseY = gridY * particleSpacing;

      // Add deterministic pseudo-random offset based on grid position
      int seed = gridX * 73 + gridY * 97;
      float offsetX = (seed % 40) - 20.0f;
      float offsetY = ((seed / 40) % 40) - 20.0f;

      float worldX = baseX + offsetX;
      float worldY = baseY + offsetY;

      // Add noise-based variation
      float noiseScale = 0.01f;
      float noiseOffsetX = noiseGenerator.GetValue(worldX * noiseScale,
                                                   worldY * noiseScale, 0.0) *
                           20.0f;
      float noiseOffsetY =
          noiseGenerator.GetValue(worldX * noiseScale + 100.0,
                                  worldY * noiseScale + 100.0, 0.0) *
          20.0f;

      worldX += noiseOffsetX;
      worldY += noiseOffsetY;

      // Noise-based size variation
      float noiseSize = noiseGenerator.GetValue(baseX * noiseScale * 2.0,
                                                baseY * noiseScale * 2.0, 50.0);
      float worldRadius = 1.5f + (seed % 4) + noiseSize * 2.0f;

      Vector2 screenPoint = Coordinate::WorldToScreen({worldX, worldY});
      float screenRadius = Coordinate::WorldToScreen(worldRadius);
      DrawCircle(screenPoint.x, screenPoint.y, screenRadius,
                 backgroundParticles);
    }
  }

  // 2. Horizontal streaks with noise-based wave distortion
  Color midStreaks = {50, 55, 60, 120};
  int streakSpacing = 100; // streaks every 100 world units

  for (int streakY = (int)(worldMin.y / streakSpacing);
       streakY <= (int)(worldMax.y / streakSpacing); streakY++) {
    float baseY = streakY * streakSpacing;
    float worldThickness = 3.0f + (streakY % 3);

    // Create wavy lines using noise
    int segments = 20;
    float segmentWidth = (worldMax.x - worldMin.x) / segments;

    for (int seg = 0; seg < segments; seg++) {
      float segmentStart = worldMin.x + segmentWidth * seg;
      float segmentEnd = worldMin.x + segmentWidth * (seg + 1);

      float noiseScale = 0.005f;
      float waveOffset1 =
          noiseGenerator.GetValue(segmentStart * noiseScale, baseY * noiseScale,
                                  streakY * 10.0) *
          15.0f;
      float waveOffset2 =
          noiseGenerator.GetValue(segmentEnd * noiseScale, baseY * noiseScale,
                                  streakY * 10.0) *
          15.0f;

      Vector2 startScreen =
          Coordinate::WorldToScreen({segmentStart, baseY + waveOffset1});
      Vector2 endScreen =
          Coordinate::WorldToScreen({segmentEnd, baseY + waveOffset2});
      float screenThickness = Coordinate::WorldToScreen(worldThickness);
      DrawLineEx(startScreen, endScreen, screenThickness, midStreaks);
    }
  }

  // 3. Larger circular elements with noise-based clustering
  Color foregroundLight = {60, 65, 70, 100};
  Color foregroundDark = {35, 40, 45, 100};
  int clusterSpacing = 150; // clusters every 150 world units

  for (int gridX = (int)(worldMin.x / clusterSpacing);
       gridX <= (int)(worldMax.x / clusterSpacing); gridX++) {
    for (int gridY = (int)(worldMin.y / clusterSpacing);
         gridY <= (int)(worldMax.y / clusterSpacing); gridY++) {
      float baseX = gridX * clusterSpacing;
      float baseY = gridY * clusterSpacing;

      // Use noise to create clustering effect
      float noiseScale = 0.008f;
      float clusterNoise = noiseGenerator.GetValue(baseX * noiseScale,
                                                   baseY * noiseScale, 200.0);

      // Only draw if noise value is above threshold (creates clusters)
      if (clusterNoise > -0.3f) {
        float worldX = baseX + clusterNoise * 30.0f;
        float worldY =
            baseY + noiseGenerator.GetValue(baseX * noiseScale + 300.0,
                                            baseY * noiseScale + 300.0, 200.0) *
                        30.0f;
        float worldRadius =
            30.0f + ((gridX + gridY) % 20) + clusterNoise * 10.0f;

        Vector2 screenPoint = Coordinate::WorldToScreen({worldX, worldY});
        float screenRadius = Coordinate::WorldToScreen(worldRadius);
        Color elementColor =
            (clusterNoise > 0.0f) ? foregroundLight : foregroundDark;
        DrawCircle(screenPoint.x, screenPoint.y, screenRadius, elementColor);
      }
    }
  }

  // 4. Small surface details with density variation
  Color surfaceDetails = {70, 75, 80, 80};
  int detailSpacing = 80; // details every 80 world units

  for (int gridX = (int)(worldMin.x / detailSpacing);
       gridX <= (int)(worldMax.x / detailSpacing); gridX++) {
    for (int gridY = (int)(worldMin.y / detailSpacing);
         gridY <= (int)(worldMax.y / detailSpacing); gridY++) {
      float baseX = gridX * detailSpacing;
      float baseY = gridY * detailSpacing;

      // Use noise for density - only draw some details
      float densityNoise =
          noiseGenerator.GetValue(baseX * 0.02f, baseY * 0.02f, 400.0);
      if (densityNoise > 0.2f) {
        float worldX = baseX + densityNoise * 15.0f;
        float worldY =
            baseY + noiseGenerator.GetValue(baseX * 0.02f + 500.0,
                                            baseY * 0.02f + 500.0, 400.0) *
                        15.0f;
        float worldRadius = 3.0f + ((gridX + gridY) % 6) + densityNoise * 3.0f;

        Vector2 screenPoint = Coordinate::WorldToScreen({worldX, worldY});
        float screenRadius = Coordinate::WorldToScreen(worldRadius);
        DrawCircle(screenPoint.x, screenPoint.y, screenRadius, surfaceDetails);
      }
    }
  }

  // 5. Large terrain features for distant exploration
  Color terrainFeatures = {25, 30, 35, 150};
  int terrainSpacing = 300; // terrain features every 300 world units

  for (int gridX = (int)(worldMin.x / terrainSpacing);
       gridX <= (int)(worldMax.x / terrainSpacing); gridX++) {
    for (int gridY = (int)(worldMin.y / terrainSpacing);
         gridY <= (int)(worldMax.y / terrainSpacing); gridY++) {
      float baseX = gridX * terrainSpacing;
      float baseY = gridY * terrainSpacing;

      // Large-scale terrain noise
      float terrainNoise =
          noiseGenerator.GetValue(baseX * 0.003f, baseY * 0.003f, 600.0);
      if (terrainNoise > -0.1f) {
        float worldX = baseX + terrainNoise * 100.0f;
        float worldY =
            baseY + noiseGenerator.GetValue(baseX * 0.003f + 700.0,
                                            baseY * 0.003f + 700.0, 600.0) *
                        100.0f;
        float worldRadius =
            80.0f + ((gridX + gridY) % 40) + terrainNoise * 50.0f;

        Vector2 screenPoint = Coordinate::WorldToScreen({worldX, worldY});
        float screenRadius = Coordinate::WorldToScreen(worldRadius);
        DrawCircle(screenPoint.x, screenPoint.y, screenRadius, terrainFeatures);
      }
    }
  }

  // 6. Distant atmospheric elements
  Color atmosphericElements = {55, 60, 65, 60};
  int atmosphericSpacing = 120; // atmospheric elements every 120 world units

  for (int gridX = (int)(worldMin.x / atmosphericSpacing);
       gridX <= (int)(worldMax.x / atmosphericSpacing); gridX++) {
    for (int gridY = (int)(worldMin.y / atmosphericSpacing);
         gridY <= (int)(worldMax.y / atmosphericSpacing); gridY++) {
      float baseX = gridX * atmosphericSpacing;
      float baseY = gridY * atmosphericSpacing;

      // Atmospheric density variation
      float atmosphericNoise =
          noiseGenerator.GetValue(baseX * 0.006f, baseY * 0.006f, 800.0);
      if (atmosphericNoise > 0.1f) {
        float worldX = baseX + atmosphericNoise * 60.0f;
        float worldY =
            baseY + noiseGenerator.GetValue(baseX * 0.006f + 900.0,
                                            baseY * 0.006f + 900.0, 800.0) *
                        60.0f;
        float worldRadius =
            15.0f + ((gridX + gridY) % 12) + atmosphericNoise * 8.0f;

        Vector2 screenPoint = Coordinate::WorldToScreen({worldX, worldY});
        float screenRadius = Coordinate::WorldToScreen(worldRadius);
        DrawCircle(screenPoint.x, screenPoint.y, screenRadius,
                   atmosphericElements);
      }
    }
  }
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
  float lineThickness = Coordinate::PPM * 0.5f;
  Color gridColor = LIGHTGRAY;

  // Draw vertical lines
  int startGridX = (int)(worldMin.x / gridSpacing) - 1;
  int endGridX = (int)(worldMax.x / gridSpacing) + 1;

  for (int gridX = startGridX; gridX <= endGridX; gridX++) {
    float worldX = gridX * gridSpacing;
    Vector2 startScreen = Coordinate::WorldToScreen({worldX, worldMin.y});
    Vector2 endScreen = Coordinate::WorldToScreen({worldX, worldMax.y});
    DrawLineEx(startScreen, endScreen, lineThickness, gridColor);
  }

  // Draw horizontal lines
  int startGridY = (int)(worldMin.y / gridSpacing) - 1;
  int endGridY = (int)(worldMax.y / gridSpacing) + 1;

  for (int gridY = startGridY; gridY <= endGridY; gridY++) {
    float worldY = gridY * gridSpacing;
    Vector2 startScreen = Coordinate::WorldToScreen({worldMin.x, worldY});
    Vector2 endScreen = Coordinate::WorldToScreen({worldMax.x, worldY});
    DrawLineEx(startScreen, endScreen, lineThickness, gridColor);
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
