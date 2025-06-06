#include "piki.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp"
#include "raylib.h"
#include "texture_manager.hpp"

Texture2D Piki::drawTexture() {
  double size = Constants::PIKI_SIZE;
  auto &textureManager = TextureManager::getInstance();
  // Calculate the total length of the Piki (head + body + tail)
  double headRadius = size * 0.25f;
  double bodyRadius = size * 0.15f;
  double tailRadius = size * 0.1f;
  double totalLength = (2 * headRadius) + (2 * bodyRadius) + (2 * tailRadius);

  // Create image size based on Piki's total length in screen coordinates
  int textureWidth = (int)(totalLength * Coordinate::PPM);
  int textureHeight = (int)(size * Coordinate::PPM); // Height based on size
  Image pikiImage = GenImageColor(textureWidth, textureHeight, BLANK);

  // Calculate positions relative to the new texture size
  double centerX =
      textureWidth - headRadius * Coordinate::PPM; // Head at the right side
  double centerY = textureHeight / 2.0f;

  // Draw the body parts from right to left
  ImageDrawCircle(&pikiImage, centerX, centerY, headRadius * Coordinate::PPM,
                  BLUE); // Head
  ImageDrawCircle(&pikiImage,
                  centerX - (headRadius + bodyRadius) * Coordinate::PPM,
                  centerY, bodyRadius * Coordinate::PPM, BLUE); // Body
  ImageDrawCircle(&pikiImage,
                  centerX - (headRadius + 2 * bodyRadius + tailRadius) *
                                Coordinate::PPM,
                  centerY, tailRadius * Coordinate::PPM, BLUE); // Tail

  // Draw eyes
  double eyeRadius = headRadius * 0.4f * Coordinate::PPM;
  double eyeDistance = headRadius * 0.9f * Coordinate::PPM;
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
    Vector2 position = Coordinate::WorldToScreen(worldPosition);

    // Calculate the size based on the creature's size
    double size = this->size * Coordinate::PPM;

    // Draw the entire Piki texture
    DrawTexturePro(pikiTexture,
                   {0, 0, (float)pikiTexture.width, (float)pikiTexture.height},
                   {(float)(position.x - size / 2),
                    (float)(position.y - size / 2), (float)size, (float)size},
                   {(float)(size / 2), (float)(size / 2)},
                   angle * RAD2DEG, // Convert radians to degrees
                   WHITE);
  }
}

// We can remove drawBody() and drawEyes() since we're using a single texture
void Piki::drawBody() {}
void Piki::drawEyes() {}
