#include "creature.hpp"
#include "constants.hpp"
#include "coordinate.hpp"
#include "game.hpp"
#include "raymath.h"

Creature::Creature() : Entity(EntityType::Entity2D) {
  family = Constants::Family::None;
  hp = maxHp;
  energy = initialEnergy;
  isBorn = true;
  bornOn = time(nullptr);
}

Creature::~Creature() {
  // Physics body is already cleaned up in die() method
  // No need to destroy it again here to prevent double-delete
}

void Creature::ready() {
  readyBody(spawnPosition, spawnRotation);
  readyRayCasts();
}

void Creature::readyBody(b2Vec2 position, b2Rot rotation) {
  auto &game = Game::getInstance();
  b2BodyDef bodyDef = b2DefaultBodyDef();
  bodyDef.type = b2_dynamicBody;
  bodyDef.position = position;
  bodyDef.rotation = rotation;
  bodyDef.linearDamping = 0.0f;
  bodyDef.angularDamping = 0.0f;
  bodyId = b2CreateBody(game.physicsWorldId, &bodyDef);

  b2Circle circle;
  circle.center = (b2Vec2){0, 0};
  circle.radius = size / 2.0f;

  b2ShapeDef shapeDef = b2DefaultShapeDef();
  shapeDef.density = 1.0f;
  shapeDef.material.friction = 0.3f;
  shapeDef.material.restitution = 0.2f;

  b2CreateCircleShape(bodyId, &shapeDef, &circle);
}

void Creature::readyRayCasts() {
  // Create ray casters and store them in a vector
  float castAngle = -visionAngle / 2.0f;
  int numRayCasts = numVisionZones * numRayCastsPerZone;
  float castArc = visionAngle / (numRayCasts - 1);

  for (int i = 0; i < numRayCasts; i++) {
    // Calculate the end point of the ray
    b2Rot rot =
        b2MakeRot(castAngle * M_PI / 180.0f); // Convert degrees to radians
    b2Vec2 castPoint = b2RotateVector(rot, (b2Vec2){visionRange, 0.0f});

    // Create raycast input
    b2RayCastInput input;
    input.origin = (b2Vec2){0.0f, 0.0f}; // Start from creature's center
    input.translation = castPoint;       // Translation vector from origin
    input.maxFraction = 1.0f;            // Check full length of ray

    // Store the raycast input
    rayCasts.push_back(input);

    // Increment angle for next ray
    castAngle += castArc;
  }
}

void Creature::update() {
  if (!isBorn || isDead || !b2Body_IsValid(bodyId) || !nn) {
    return;
  }

  float delta = GetFrameTime();

  // 1. Age always increments (safe operation, no side effects)
  processAge(delta);

  // 2. Update cooldowns (safe operation, no side effects)
  processCooldowns(delta);

  // 3. Think and act while alive (requires valid physics body)
  processNeuralNet(delta);

  // 4. Pay metabolic and movement costs (can cause death via energy
  // depletion)
  processLivingCost(delta);

  // 5. Check for death last (after all costs have been paid)
  processHp(delta);
}

void Creature::processHp(float delta) {
  if (hp <= 0) {
    die();
  }
}

void Creature::processAge(float delta) { age += delta; }

void Creature::processLivingCost(float delta) {
  float cost = metabolicCost * delta;
  if (isBodyMoving) {
    cost += movementCost * delta;
  }
  deductEnergy(cost);
}

void Creature::processCooldowns(float delta) {
  if (foodWait > 0) {
    foodWait -= delta;
  }
}

void Creature::processNeuralNet(float delta) {
  if (nn) {
    if (clockWaitTime >= maxClockWaitTime) {
      const std::vector<double> senses = sense();
      const std::vector<double> actions = nn->update(senses);
      act(actions);
      clockWaitTime = 0.0f;
    } else {
      clockWaitTime += delta;
    }
  }
}

std::vector<double> Creature::sense() const {
  std::vector<double> senses = {};
  const std::vector<double> state = senseState();
  const std::vector<double> physicalState = sensePhysicalState();
  const std::vector<double> itemsInSight = senseItemsInSight();
  senses.insert(senses.end(), state.begin(), state.end());
  senses.insert(senses.end(), physicalState.begin(), physicalState.end());
  senses.insert(senses.end(), itemsInSight.begin(), itemsInSight.end());
  return senses;
}

std::vector<double> Creature::senseState() const {
  std::vector<double> senses;
  senses.push_back(hp / maxHp);
  senses.push_back(energy / maxEnergy);
  return senses;
}

std::vector<double> Creature::sensePhysicalState() const {
  std::vector<double> senses;
  b2Vec2 velocity = b2Body_GetLinearVelocity(bodyId);
  float angularVelocity = b2Body_GetAngularVelocity(bodyId);
  // TODO: needs to be 0 to 1
  senses.push_back(b2Length(velocity));
  senses.push_back(Remap(b2Atan2(velocity.y, velocity.x), -M_PI, M_PI, -1, 1));
  // TODO: needs to be 0 to 1
  senses.push_back(angularVelocity);
  return senses;
}

std::vector<double> Creature::senseItemsInSight() const {
  std::vector<double> senses;
  for (int i = 0; i < numVisionZones; i++) {
    float relativeDistance = 1.0f; // Default to max distance
    float relativeAngle = 0.0f;    // Default to center
    float itemType = 0.0f;         // Default to no item

    // Check all raycasts in this zone
    for (int j = 0; j < numRayCastsPerZone; j++) {
      int index = i * numRayCastsPerZone + j;
      b2RayCastInput input = rayCasts[index];

      // Get the world position of the creature
      b2Vec2 worldOrigin = b2Body_GetWorldPoint(bodyId, input.origin);

      // Create a filter that accepts all shapes
      b2QueryFilter filter;
      filter.categoryBits = 0xFFFF;
      filter.maskBits = 0xFFFF;

      // Perform the raycast
      b2RayResult result = b2World_CastRayClosest(
          b2Body_GetWorld(bodyId), worldOrigin, input.translation, filter);

      if (result.hit) {
        // Only update if this hit is closer than previous
        if (result.fraction < relativeDistance) {
          relativeDistance = result.fraction;

          // Calculate relative angle (-1 to 1)
          b2Vec2 hitPoint =
              b2Add(worldOrigin, b2MulSV(result.fraction, input.translation));
          float angle =
              b2Body_GetTransform(bodyId).q.s -
              atan2f(hitPoint.y - worldOrigin.y, hitPoint.x - worldOrigin.x);
          relativeAngle = angle / M_PI; // Normalize to -1 to 1

          // TODO: Implement item type detection
          itemType = 0.0f;
        }
      }
    }

    // Add the sensor data for this zone
    senses.push_back(relativeDistance);
    senses.push_back(relativeAngle);
    senses.push_back(itemType);
  }
  return senses;
}

void Creature::act(const std::vector<double> &actions) {
  actMove(actions[0]);
  actTurn(actions[1]);
}

void Creature::actMove(const double action) {
  b2Vec2 velocity = b2Body_GetLinearVelocity(bodyId);
  float speed = b2Length(velocity);
  if (speed >= maxSpeed) {
    return;
  }
  const double moveIntensity = Remap(action, 0, 1, -1, 1);
  if (moveIntensity < -0.2 || moveIntensity > 0.2) {
    isBodyMoving = true;
    b2Vec2 finalImpulse = {0, 0};
    b2Rot rotation = b2Body_GetRotation(bodyId);
    if (moveIntensity > 0) {
      finalImpulse = b2RotateVector(rotation, maxForce);
      finalImpulse = b2MulSV(moveIntensity, finalImpulse);
    } else {
      finalImpulse = b2RotateVector(rotation, maxForce);
      finalImpulse = b2MulSV(-1.0f * 0.2f * moveIntensity, finalImpulse);
    }
    b2Body_ApplyLinearImpulseToCenter(bodyId, finalImpulse, true);
  }
}

void Creature::actTurn(const double action) {
  float angularVelocity = b2Body_GetAngularVelocity(bodyId);
  if (abs(angularVelocity) >= maxTurnSpeed) {
    return;
  }
  const double turnIntensity = Remap(action, 0, 1, -1, 1);
  if (turnIntensity < -0.2 || turnIntensity > 0.2) {
    b2Body_ApplyTorque(bodyId, turnIntensity * maxTorque, true);
  }
}

void Creature::draw() {
  if (b2Body_IsValid(bodyId)) {
    drawBody();
    drawEyes();
  }
}

void Creature::drawBody() {
  b2Vec2 position = b2Body_GetPosition(bodyId);
  b2Rot rotation = b2Body_GetRotation(bodyId);

  Vector2 screenPos = Coordinate::WorldToScreen(position);
  float screenSize = Coordinate::WorldToScreen(size);
  DrawCircle(screenPos.x, screenPos.y, screenSize / 2.0f, BLUE);
}

void Creature::drawEyes() {
  b2Vec2 position = b2Body_GetPosition(bodyId);
  b2Rot rotation = b2Body_GetRotation(bodyId);
  float eyeRadius = Coordinate::WorldToScreen(0.2f * size);
  b2Vec2 eyePositions[2];
  eyePositions[0] = b2Add(
      position,
      b2RotateVector(b2MakeRot(b2Rot_GetAngle(rotation) + (visionAngle / 2.0f)),
                     (b2Vec2){size * 0.5f, 0}));
  eyePositions[1] = b2Add(
      position,
      b2RotateVector(b2MakeRot(b2Rot_GetAngle(rotation) - (visionAngle / 2.0f)),
                     (b2Vec2){size * 0.5f, 0}));
  for (int i = 0; i < 2; i++) {
    Vector2 screenEyePos = Coordinate::WorldToScreen(eyePositions[i]);
    DrawCircle(screenEyePos.x, screenEyePos.y, eyeRadius, WHITE);
    DrawCircle(screenEyePos.x, screenEyePos.y, 1, BLACK);
  }
}

void Creature::addGenome(Genome *genome) {
  this->genome = genome;
  // Create default neural net params
  NeuralNetParams params;
  params.isRunTypeActive = true;
  params.shouldActivateInputs = true;

  // Create the neural network with the genome's neurons and links
  this->nn = std::make_unique<NeuralNet>(params, this->genome->neurons,
                                         this->genome->links);
}

void Creature::die() {
  isDead = true;
  diedOn = time(nullptr);

  // Immediately clean up the physics body to prevent use-after-free
  if (b2Body_IsValid(bodyId)) {
    b2DestroyBody(bodyId);
    bodyId = b2_nullBodyId;
  }

  if (genome) {
    genome->fitness = fitness;
  }

  // Call the death callback if one is set
  if (onDeath) {
    onDeath(this);
  }
}

void Creature::deductHp(float damage) {
  if (damage > hp) {
    hp = 0;
  } else {
    hp -= damage;
  }
}

void Creature::deductEnergy(float cost) {
  float diff = energy - cost;
  if (diff < 0) {
    energy = 0;
    deductHp(abs(diff));
  } else {
    energy -= cost;
  }
}

float Creature::getFitness() const {
  float fitness = 0.0;
  fitness += foodCount;
  return fitness;
}
