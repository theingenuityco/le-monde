#include "piki.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp"
#include "raylib.h"

Pikis::Pikis(b2WorldId worldId, CreatureFamily family, b2Vec2 position,
             b2Rot rotation)
    : Creature(worldId, family, position, rotation) {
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

void Pikis::ready() {
  readyBody();
  readyRayCasts();
  readyTexture();
}

void Pikis::readyTexture() {
  auto &textureManager = TextureManager::getInstance();
  if (!textureManager.hasTexture(PIKI_TEXTURE_KEY)) {
    // Calculate the total length of the Piki (head + body + tail)
    float headRadius = size * 0.25f;
    float bodyRadius = size * 0.15f;
    float tailRadius = size * 0.1f;
    float totalLength = (2 * headRadius) + (2 * bodyRadius) + (2 * tailRadius);

    // Create image size based on Piki's total length in screen coordinates
    int textureWidth = (int)(totalLength * Coordinate::PPM);
    int textureHeight = (int)(size * Coordinate::PPM); // Height based on size
    Image pikiImage = GenImageColor(textureWidth, textureHeight, BLANK);

    // Calculate positions relative to the new texture size
    float centerX =
        textureWidth - headRadius * Coordinate::PPM; // Head at the right side
    float centerY = textureHeight / 2.0f;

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
    float eyeRadius = headRadius * 0.4f * Coordinate::PPM;
    float eyeDistance = headRadius * 0.9f * Coordinate::PPM;
    float eyeAngleOffset = M_PI / 3.0f;

    // Calculate eye positions
    Vector2 center = {centerX, centerY};
    Vector2 leftEyePos = {center.x + cosf(eyeAngleOffset) * eyeDistance,
                          center.y + sinf(eyeAngleOffset) * eyeDistance};
    Vector2 rightEyePos = {center.x + cosf(-eyeAngleOffset) * eyeDistance,
                           center.y + sinf(-eyeAngleOffset) * eyeDistance};

    // Draw eyes and pupils
    ImageDrawCircle(&pikiImage, leftEyePos.x, leftEyePos.y, eyeRadius, WHITE);
    ImageDrawCircle(&pikiImage, rightEyePos.x, rightEyePos.y, eyeRadius, WHITE);
    ImageDrawCircle(&pikiImage, leftEyePos.x, leftEyePos.y, eyeRadius * 0.3f,
                    BLACK);
    ImageDrawCircle(&pikiImage, rightEyePos.x, rightEyePos.y, eyeRadius * 0.3f,
                    BLACK);

    textureManager.loadTextureFromImage(PIKI_TEXTURE_KEY, pikiImage);
    UnloadImage(pikiImage);
  }
}

void Pikis::readyBody() {
  b2BodyDef bodyDef = b2DefaultBodyDef();
  bodyDef.type = b2_dynamicBody;
  bodyDef.position = spawnPosition;
  bodyDef.rotation = spawnRotation;
  bodyDef.linearDamping = 0.3f;
  bodyDef.angularDamping = 0.3f;
  bodyId = b2CreateBody(Game::physicsWorldId, &bodyDef);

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

void Pikis::draw() {
  auto &textureManager = TextureManager::getInstance();
  Texture2D &pikiTexture = textureManager.getTexture(PIKI_TEXTURE_KEY);

  // Get the body position and rotation
  b2Vec2 worldPosition = b2Body_GetPosition(bodyId);
  b2Rot rotation = b2Body_GetRotation(bodyId);
  float angle = b2Rot_GetAngle(rotation);
  Vector2 position = Coordinate::WorldToScreen(worldPosition);

  // Calculate the size based on the creature's size
  float size = this->size * Coordinate::PPM;

  // Draw the entire Piki texture
  DrawTexturePro(pikiTexture,
                 {0, 0, (float)pikiTexture.width, (float)pikiTexture.height},
                 {position.x - size / 2, position.y - size / 2, size, size},
                 {size / 2, size / 2},
                 angle * RAD2DEG, // Convert radians to degrees
                 WHITE);
}

// We can remove drawBody() and drawEyes() since we're using a single texture
void Pikis::drawBody() {}
void Pikis::drawEyes() {}
