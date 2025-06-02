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
  drawBody();
  drawEyes();
}

void Pikis::drawBody() {
  b2ShapeId shapes[3];
  b2Body_GetShapes(bodyId, shapes, 3);
  for (int i = 0; i < 3; i++) {
    b2ShapeId shapeId = shapes[i];
    const b2Circle circle = b2Shape_GetCircle(shapeId);
    const b2Vec2 worldPosition = b2Body_GetWorldPoint(bodyId, circle.center);
    const Vector2 position = Coordinate::WorldToScreen(worldPosition);
    DrawCircle(position.x, position.y, circle.radius * Coordinate::PPM, BLUE);
  }
}

void Pikis::drawEyes() {
  // Get the head circle (last shape)
  b2ShapeId shapes[3];
  b2Body_GetShapes(bodyId, shapes, 3);
  // Use last shape as head
  const b2Circle headCircle = b2Shape_GetCircle(shapes[2]);

  float eyeRadius = Coordinate::WorldToScreen(0.12f * size);
  float eyeDistance = headCircle.radius * 0.9f; // Distance from center to eye
  float eyeAngleOffset =
      M_PI / 3.0f; // Radians, adjust for how far apart the eyes are

  // // The head's center is already in world space and oriented
  // // So we just need to offset the eyes relative to the head's orientation
  // b2Rot headRot = b2Body_GetRotation(bodyId);
  // float headAngle = b2Rot_GetAngle(headRot);

  // Calculate eye positions relative to the head's orientation
  b2Vec2 leftEyeOffset =
      b2RotateVector(b2MakeRot(eyeAngleOffset), (b2Vec2){eyeDistance, 0});
  b2Vec2 rightEyeOffset =
      b2RotateVector(b2MakeRot(-eyeAngleOffset), (b2Vec2){eyeDistance, 0});

  b2Vec2 eyePositions[2];
  eyePositions[0] = b2Add(headCircle.center, leftEyeOffset);
  eyePositions[1] = b2Add(headCircle.center, rightEyeOffset);

  for (int i = 0; i < 2; i++) {
    Vector2 screenEyePos = Coordinate::WorldToScreen(
        b2Body_GetWorldPoint(bodyId, eyePositions[i]));
    DrawCircle(screenEyePos.x, screenEyePos.y, eyeRadius, WHITE);
    DrawCircle(screenEyePos.x, screenEyePos.y, eyeRadius * 0.3f,
               BLACK); // Pupil
  }
}
