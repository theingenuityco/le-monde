#include "piki.hpp"
#include "constants.hpp"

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
  visionAngle = Constants::PIKI_VISION_ANGLE;
  visionRange = Constants::PIKI_VISION_RANGE;
  //   energyValue = Constants::PIKI_ENERGY_VALUE;
}

void Creature::initBody(b2WorldId worldId, b2Vec2 position, b2Rot rotation) {
  b2BodyDef bodyDef = b2DefaultBodyDef();
  bodyDef.type = b2_dynamicBody;
  bodyDef.position = position;
  bodyDef.rotation = rotation;
  bodyDef.linearDamping = 0.0f;
  bodyDef.angularDamping = 0.0f;
  bodyId = b2CreateBody(worldId, &bodyDef);

  b2Circle circle;
  circle.center = (b2Vec2){0, 0};
  circle.radius = size / 2.0f;

  b2ShapeDef shapeDef = b2DefaultShapeDef();
  shapeDef.density = 1.0f;
  shapeDef.material.friction = 0.3f;
  shapeDef.material.restitution = 0.2f;

  b2CreateCircleShape(bodyId, &shapeDef, &circle);
}

// func _ready_collision_objects() -> void:
// 	var collision_head: CollisionShape2D = $CollisionHead
// 	var collision_body: CollisionShape2D = $CollisionBody
// 	var collision_tail: CollisionShape2D = $CollisionTail

// 	var head_radius = (0.5 * _size) / 2
// 	var body_radius = (0.3 * _size) / 2
// 	var tail_radius = (0.2 * _size) / 2

// 	collision_head.shape.radius = head_radius
// 	collision_body.shape.radius = body_radius
// 	collision_tail.shape.radius = tail_radius

// 	collision_head.position = Vector2.ZERO
// 	collision_body.position = Vector2(-(head_radius + body_radius), 0)
// 	collision_tail.position = Vector2(-(head_radius + (2 * body_radius) +
// tail_radius), 0)
