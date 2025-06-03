#pragma once

#include "box2d/box2d.h"
#include "constants.hpp"
#include "entity.hpp"
#include "genome.hpp"
#include "neural_net.hpp"
#include "raylib.h"

// Forward declaration
class Creature;

// Callback function pointer type for death events
using DeathCallback = void (*)(Creature *creature);

class Creature : public Entity {
public:
  Constants::Family family;

  // Spawnposition & rotation
  b2Vec2 spawnPosition;
  b2Rot spawnRotation;

  // Physics Body
  b2BodyId bodyId{b2_nullBodyId}; // Box2D body ID
  float size{10.0f};              // Size of the creature

  // Neural Network Components
  float maxClockWaitTime{0.2f}; // Maximum time between clock ticks (in seconds)
  float clockWaitTime{0.0f};    // Time between clock ticks (in seconds)
  Genome *genome{nullptr};      // Genetic information
  std::unique_ptr<NeuralNet> nn{nullptr}; // Neural network for decision making

  // Body
  bool isBodyMoving{false};

  // Physics Properties
  // Maximum force the creature can apply
  b2Vec2 maxForce{100.0f, 0.0f};
  float maxSpeed{10.0f};     // Maximum speed
  float maxTorque{100.0f};   // Maximum turning force
  float maxTurnSpeed{10.0f}; // Maximum turning speed

  // Health & Energy System
  float maxHp{10.0f};         // Maximum health points
  float hp{10.0f};            // Current health
  float initialEnergy{20.0f}; // Starting energy
  float maxEnergy{100.0f};    // Maximum energy
  float energy{20.0f};        // Current energy

  // Food & Metabolism
  float foodCount{0.0f};     // Amount of food consumed
  float foodWait{0.0f};      // Cooldown between eating
  float metabolicCost{0.2f}; // Base energy cost
  float movementCost{0.8f};  // Energy cost for movement

  // Vision System
  float visionAngle{120.0f};            // Total angle of vision in degrees
  float visionRange{100.0f};            // How far the creature can see
  int numVisionZones{3};                // Number of vision zones
  int numRayCastsPerZone{12};           // Number of raycasts per zone
  std::vector<b2RayCastInput> rayCasts; // Store raycast inputs

  // Life Cycle
  float age{0.0f};     // Creature's age
  float bornOn{0.0f};  // Birth timestamp
  float diedOn{0.0f};  // Death timestamp
  bool isDead{false};  // Death state
  bool isBorn{false};  // Birth state
  float fitness{0.0f}; // Evolutionary fitness score

  // Death callback
  DeathCallback onDeath{nullptr}; // Callback function pointer for death events

  Creature();
  ~Creature();

  void ready() override;
  void readyBody(b2Vec2 position, b2Rot rotation);
  void readyRayCasts();

  void addGenome(Genome *genome);

  void processHp(float delta);
  void processAge(float delta);
  void processLivingCost(float delta);
  void processCooldowns(float delta);
  void processNeuralNet(float delta);

  // Sensing
  std::vector<double> sense() const;
  std::vector<double> senseState() const;
  std::vector<double> sensePhysicalState() const;
  std::vector<double> senseItemsInSight() const;

  // Actions
  void act(const std::vector<double> &actions);
  void actMove(const double action);
  void actTurn(const double action);

  void deductHp(float damage);
  void deductEnergy(float cost);
  float getFitness() const;

  // Life cycle methods
  void die();
  void update() override;

  // Draw
  void draw() override;
  void drawBody();
  void drawEyes();
};

// Note: Old GDScript code removed - replaced with C++ callback system
