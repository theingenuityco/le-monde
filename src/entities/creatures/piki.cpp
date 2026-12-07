#include "piki.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp"
#include "raylib.h"
#include "texture_manager.hpp"

Texture2D Piki::drawTexture() {
  double size = Constants::PIKI_SIZE;
  auto &textureManager = TextureManager::getInstance();

  // Use high resolution square texture for smooth scaling
  const int TEXTURE_SIZE = 512;   // High resolution: 512x512
  const int TEXTURE_HEIGHT = 512; // Now same as width

  // Calculate the total length of the Piki (head + body + tail) in texture
  // units
  double headRadius = size * 0.25f;
  double bodyRadius = size * 0.15f;
  double tailRadius = size * 0.1f;
  double totalLength = (2 * headRadius) + (2 * bodyRadius) + (2 * tailRadius);

  // Scale to fit texture
  double scale = TEXTURE_SIZE / totalLength;

  Image pikiImage = GenImageColor(TEXTURE_SIZE, TEXTURE_HEIGHT, BLANK);

  // Calculate positions relative to the texture size
  double centerX =
      TEXTURE_SIZE - (headRadius * scale); // Head at the right side
  double centerY = TEXTURE_HEIGHT / 2.0f; // Center vertically in square texture

  // Draw the body parts from right to left with larger radii for smoother
  // appearance
  ImageDrawCircle(&pikiImage, centerX, centerY, headRadius * scale,
                  BLUE); // Head
  ImageDrawCircle(&pikiImage, centerX - (headRadius + bodyRadius) * scale,
                  centerY, bodyRadius * scale, BLUE); // Body
  ImageDrawCircle(&pikiImage,
                  centerX - (headRadius + 2 * bodyRadius + tailRadius) * scale,
                  centerY, tailRadius * scale, BLUE); // Tail

  // Draw eyes with higher precision
  double eyeRadius = headRadius * 0.4f * scale;
  double eyeDistance = headRadius * 0.9f * scale;
  double eyeAngleOffset = M_PI / 3.0f;

  // Calculate eye positions
  Vector2 center = {(float)centerX, (float)centerY};
  Vector2 leftEyePos = {(float)(center.x + cosf(eyeAngleOffset) * eyeDistance),
                        (float)(center.y + sinf(eyeAngleOffset) * eyeDistance)};
  Vector2 rightEyePos = {
      (float)(center.x + cosf(-eyeAngleOffset) * eyeDistance),
      (float)(center.y + sinf(-eyeAngleOffset) * eyeDistance)};

  // Draw eyes and pupils
  ImageDrawCircle(&pikiImage, leftEyePos.x, leftEyePos.y, eyeRadius, WHITE);
  ImageDrawCircle(&pikiImage, rightEyePos.x, rightEyePos.y, eyeRadius, WHITE);
  ImageDrawCircle(&pikiImage, leftEyePos.x, leftEyePos.y, eyeRadius * 0.3f,
                  BLACK);
  ImageDrawCircle(&pikiImage, rightEyePos.x, rightEyePos.y, eyeRadius * 0.3f,
                  BLACK);

  Texture2D texture = LoadTextureFromImage(pikiImage);
  UnloadImage(pikiImage);

  // Set texture filter to bilinear for smooth 2D scaling
  SetTextureFilter(texture, TEXTURE_FILTER_BILINEAR);

  return texture;
}

Piki::Piki() : Creature() {
  family = Constants::Family::Piki;
  maxHp = Constants::PIKI_MAX_HP;
  initialEnergy = Constants::PIKI_INITIAL_ENERGY;
  maxEnergy = Constants::PIKI_MAX_ENERGY;
  maxClockWaitTime = 1.0 / Constants::PIKI_CLOCK_SPEED;
  size = Constants::PIKI_SIZE;
  maxTorque = Constants::PIKI_MAX_TORQUE;
  maxForce = Constants::PIKI_MAX_FORCE;
  maxSpeed = Constants::PIKI_MAX_SPEED;
  maxTurnSpeed = Constants::PIKI_MAX_TURN_SPEED;
  visionAngle = Constants::PIKI_VISION_ANGLE;
  visionRange = Constants::PIKI_VISION_RANGE;
  //   energyValue = Constants::PIKI_ENERGY_VALUE;
}

void Piki::ready() {
  readyBody();
  readyRayCasts();
}

void Piki::readyBody() {
  auto &game = Game::getInstance();
  b2BodyDef bodyDef = b2DefaultBodyDef();
  bodyDef.type = b2_dynamicBody;
  bodyDef.position = spawnPosition;
  bodyDef.rotation = spawnRotation;
  bodyDef.linearDamping = 0.3f;
  bodyDef.angularDamping = 0.3f;
  bodyId = b2CreateBody(game.physicsWorldId, &bodyDef);

  b2Circle circleHead;
  b2Circle circleBody;
  b2Circle circleTail;

  // Calculate radii first
  circleHead.radius = 0.5f * (size / 2.0f);
  circleBody.radius = 0.3f * (size / 2.0f);
  circleTail.radius = 0.2f * (size / 2.0f);

  // Calculate positions using the known radii
  b2Vec2 headPosition = (b2Vec2){0, 0};
  b2Vec2 bodyPosition = b2Add(
      headPosition, (b2Vec2){-(circleHead.radius + circleBody.radius), 0});
  b2Vec2 tailPosition = b2Add(
      headPosition, (b2Vec2){-(circleHead.radius + (2 * circleBody.radius) +
                               circleTail.radius),
                             0});

  // Set the centers after calculating positions
  circleHead.center = headPosition;
  circleBody.center = bodyPosition;
  circleTail.center = tailPosition;

  b2ShapeDef shapeDef = b2DefaultShapeDef();
  shapeDef.density = 0.1f;
  shapeDef.material.friction = 0.3f;
  shapeDef.material.restitution = 0.2f;

  b2CreateCircleShape(bodyId, &shapeDef, &circleHead);
  b2CreateCircleShape(bodyId, &shapeDef, &circleBody);
  b2CreateCircleShape(bodyId, &shapeDef, &circleTail);
}

void Piki::draw() {
  if (b2Body_IsValid(bodyId)) {
    auto &textureManager = TextureManager::getInstance();
    Texture2D &pikiTexture = textureManager.getTexture(Piki::TEXTURE_KEY);

    // Get the body position and rotation
    b2Vec2 worldPosition = b2Body_GetPosition(bodyId);
    b2Rot rotation = b2Body_GetRotation(bodyId);
    double angle = b2Rot_GetAngle(rotation);

    // Calculate the world size - now square to match square texture
    b2Vec2 worldSize = {(float)this->size,
                        (float)this->size}; // Square world size

    // Draw using world coordinates
    Rectangle sourceRec = {0, 0, (float)pikiTexture.width,
                           (float)pikiTexture.height};
    Vector2 origin = {worldSize.x / 2 + (size * 0.25f),
                      worldSize.y / 2}; // Center origin for rotation

    Coordinate::DrawTextureProWorld(pikiTexture, sourceRec,
                                    {worldPosition.x, worldPosition.y},
                                    worldSize, origin, angle * RAD2DEG, WHITE);
  }
}

// We can remove drawBody() and drawEyes() since we're using a single texture
void Piki::drawBody() {}
void Piki::drawEyes() {}
