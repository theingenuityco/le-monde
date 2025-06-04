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
  Vector2 screenPos = Coordinate::WorldToScreen(Constants::WORLD_POSITION);
  Vector2 screenSize = Coordinate::WorldToScreen(Constants::WORLD_SIZE);

  // Neutral dark background color
  Color backgroundColor = {40, 45, 50, 255}; // Dark blue-gray
  DrawRectangle(screenPos.x, screenPos.y, screenSize.x, screenSize.y,
                backgroundColor);
}

void Background::drawPatterns() {
  // Add static texture patterns with noise variations

  // 1. Background particles with noise-based positioning (reduced to 200 for
  // better density)
  Color backgroundParticles = {30, 35, 40, 180};
  for (int i = 0; i < 200; i++) {
    float baseX = Constants::WORLD_POSITION.x +
                  (float)(i * 73 % (int)Constants::WORLD_SIZE.x);
    float baseY = Constants::WORLD_POSITION.y +
                  (float)(i * 97 % (int)Constants::WORLD_SIZE.y);

    // Add noise-based offset
    float noiseScale = 0.01f;
    float noiseOffsetX =
        noiseGenerator.GetValue(baseX * noiseScale, baseY * noiseScale, 0.0) *
        20.0f;
    float noiseOffsetY =
        noiseGenerator.GetValue(baseX * noiseScale + 100.0,
                                baseY * noiseScale + 100.0, 0.0) *
        20.0f;

    float worldX = baseX + noiseOffsetX;
    float worldY = baseY + noiseOffsetY;

    // Noise-based size variation
    float noiseSize = noiseGenerator.GetValue(baseX * noiseScale * 2.0,
                                              baseY * noiseScale * 2.0, 50.0);
    float worldRadius = 1.5f + (i % 4) + noiseSize * 2.0f;

    Vector2 screenPoint = Coordinate::WorldToScreen({worldX, worldY});
    float screenRadius = Coordinate::WorldToScreen(worldRadius);
    DrawCircle(screenPoint.x, screenPoint.y, screenRadius, backgroundParticles);
  }

  // 2. Horizontal streaks with noise-based wave distortion (reduced to 16)
  Color midStreaks = {50, 55, 60, 120};
  for (int i = 0; i < 16; i++) {
    float baseY = Constants::WORLD_POSITION.y +
                  (Constants::WORLD_SIZE.y / 16) * i + (i * 23 % 40);
    float worldThickness = 3.0f + (i % 3);

    // Create wavy lines using noise
    int segments = 20;
    for (int seg = 0; seg < segments; seg++) {
      float segmentStart = Constants::WORLD_POSITION.x +
                           (Constants::WORLD_SIZE.x / segments) * seg;
      float segmentEnd = Constants::WORLD_POSITION.x +
                         (Constants::WORLD_SIZE.x / segments) * (seg + 1);

      float noiseScale = 0.005f;
      float waveOffset1 =
          noiseGenerator.GetValue(segmentStart * noiseScale, baseY * noiseScale,
                                  i * 10.0) *
          15.0f;
      float waveOffset2 =
          noiseGenerator.GetValue(segmentEnd * noiseScale, baseY * noiseScale,
                                  i * 10.0) *
          15.0f;

      Vector2 startScreen =
          Coordinate::WorldToScreen({segmentStart, baseY + waveOffset1});
      Vector2 endScreen =
          Coordinate::WorldToScreen({segmentEnd, baseY + waveOffset2});
      float screenThickness = Coordinate::WorldToScreen(worldThickness);
      DrawLineEx(startScreen, endScreen, screenThickness, midStreaks);
    }
  }

  // 3. Larger circular elements with noise-based clustering (reduced to 24)
  Color foregroundLight = {60, 65, 70, 100};
  Color foregroundDark = {35, 40, 45, 100};

  for (int i = 0; i < 24; i++) {
    float baseX = Constants::WORLD_POSITION.x +
                  (float)(i * 127 % (int)Constants::WORLD_SIZE.x);
    float baseY = Constants::WORLD_POSITION.y +
                  (float)(i * 83 % (int)Constants::WORLD_SIZE.y);

    // Use noise to create clustering effect
    float noiseScale = 0.008f;
    float clusterNoise =
        noiseGenerator.GetValue(baseX * noiseScale, baseY * noiseScale, 200.0);

    // Only draw if noise value is above threshold (creates clusters)
    if (clusterNoise > -0.3f) {
      float worldX = baseX + clusterNoise * 30.0f;
      float worldY =
          baseY + noiseGenerator.GetValue(baseX * noiseScale + 300.0,
                                          baseY * noiseScale + 300.0, 200.0) *
                      30.0f;
      float worldRadius = 30.0f + (i % 20) + clusterNoise * 10.0f;

      Vector2 screenPoint = Coordinate::WorldToScreen({worldX, worldY});
      float screenRadius = Coordinate::WorldToScreen(worldRadius);
      Color elementColor =
          (clusterNoise > 0.0f) ? foregroundLight : foregroundDark;
      DrawCircle(screenPoint.x, screenPoint.y, screenRadius, elementColor);
    }
  }

  // 4. Small surface details with density variation (reduced to 80)
  Color surfaceDetails = {70, 75, 80, 80};
  for (int i = 0; i < 80; i++) {
    float baseX = Constants::WORLD_POSITION.x +
                  (float)(i * 151 % (int)Constants::WORLD_SIZE.x);
    float baseY = Constants::WORLD_POSITION.y +
                  (float)(i * 113 % (int)Constants::WORLD_SIZE.y);

    // Use noise for density - only draw some details
    float densityNoise =
        noiseGenerator.GetValue(baseX * 0.02f, baseY * 0.02f, 400.0);
    if (densityNoise > 0.2f) {
      float worldX = baseX + densityNoise * 15.0f;
      float worldY =
          baseY + noiseGenerator.GetValue(baseX * 0.02f + 500.0,
                                          baseY * 0.02f + 500.0, 400.0) *
                      15.0f;
      float worldRadius = 3.0f + (i % 6) + densityNoise * 3.0f;

      Vector2 screenPoint = Coordinate::WorldToScreen({worldX, worldY});
      float screenRadius = Coordinate::WorldToScreen(worldRadius);
      DrawCircle(screenPoint.x, screenPoint.y, screenRadius, surfaceDetails);
    }
  }

  // 5. Large terrain features for distant exploration (reduced to 12)
  Color terrainFeatures = {25, 30, 35, 150};
  for (int i = 0; i < 12; i++) {
    float baseX = Constants::WORLD_POSITION.x +
                  (float)(i * 311 % (int)Constants::WORLD_SIZE.x);
    float baseY = Constants::WORLD_POSITION.y +
                  (float)(i * 197 % (int)Constants::WORLD_SIZE.y);

    // Large-scale terrain noise
    float terrainNoise =
        noiseGenerator.GetValue(baseX * 0.003f, baseY * 0.003f, 600.0);
    if (terrainNoise > -0.1f) {
      float worldX = baseX + terrainNoise * 100.0f;
      float worldY =
          baseY + noiseGenerator.GetValue(baseX * 0.003f + 700.0,
                                          baseY * 0.003f + 700.0, 600.0) *
                      100.0f;
      float worldRadius = 80.0f + (i % 40) + terrainNoise * 50.0f;

      Vector2 screenPoint = Coordinate::WorldToScreen({worldX, worldY});
      float screenRadius = Coordinate::WorldToScreen(worldRadius);
      DrawCircle(screenPoint.x, screenPoint.y, screenRadius, terrainFeatures);
    }
  }

  // 6. Distant atmospheric elements (reduced to 40)
  Color atmosphericElements = {55, 60, 65, 60};
  for (int i = 0; i < 40; i++) {
    float baseX = Constants::WORLD_POSITION.x +
                  (float)(i * 223 % (int)Constants::WORLD_SIZE.x);
    float baseY = Constants::WORLD_POSITION.y +
                  (float)(i * 179 % (int)Constants::WORLD_SIZE.y);

    // Atmospheric density variation
    float atmosphericNoise =
        noiseGenerator.GetValue(baseX * 0.006f, baseY * 0.006f, 800.0);
    if (atmosphericNoise > 0.1f) {
      float worldX = baseX + atmosphericNoise * 60.0f;
      float worldY =
          baseY + noiseGenerator.GetValue(baseX * 0.006f + 900.0,
                                          baseY * 0.006f + 900.0, 800.0) *
                      60.0f;
      float worldRadius = 15.0f + (i % 12) + atmosphericNoise * 8.0f;

      Vector2 screenPoint = Coordinate::WorldToScreen({worldX, worldY});
      float screenRadius = Coordinate::WorldToScreen(worldRadius);
      DrawCircle(screenPoint.x, screenPoint.y, screenRadius,
                 atmosphericElements);
    }
  }
}

void Background::drawDebugGrid() {
  Vector2 screenPos = Coordinate::WorldToScreen(Constants::WORLD_POSITION);
  Vector2 screenSize = Coordinate::WorldToScreen(Constants::WORLD_SIZE);

  // Draw custom thick grid lines (debug)
  float gridSpacing =
      Coordinate::WorldToScreen(100.0f); // 100 world units spacing

  // Fixed line thickness
  float lineThickness = Coordinate::PPM * 0.5f;

  Color gridColor = LIGHTGRAY;

  // Get screen bounds
  float startX = screenPos.x;
  float endX = screenPos.x + screenSize.x;
  float startY = screenPos.y;
  float endY = screenPos.y + screenSize.y;

  // Draw vertical lines
  for (float x = startX; x <= endX; x += gridSpacing) {
    DrawLineEx({x, startY}, {x, endY}, lineThickness, gridColor);
  }

  // Draw horizontal lines
  for (float y = startY; y <= endY; y += gridSpacing) {
    DrawLineEx({startX, y}, {endX, y}, lineThickness, gridColor);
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
