#include "creature.hpp"
#include "raymath.h"

Creature::Creature(b2WorldId worldId, CreatureFamily family, b2Vec2 position, b2Rot rotation) : 
    family(family),
    // Physics Body
    bodyId(b2_nullBodyId),
    size(10.0f),
    // Neural Network Components
    clockSpeed(2.0f),
    genome(nullptr),
    nn(nullptr),
    // Body
    isBodyMoving(false),
    // Physics Properties
    maxForce((b2Vec2){200, 0}),  // Initial thrust force
    maxTorque(200.0f),          // Initial torque
    // Health
    maxHp(10.0f),
    hp(maxHp),
    // Energy
    initialEnergy(20.0f),
    maxEnergy(100.0f),
    energy(initialEnergy),
    // Food
    foodCount(0.0f),
    foodWait(0.0f),
    // Cost
    metabolicCost(0.2f),
    movementCost(0.8f),
    // Life cycle
    age(0.0f),
    bornOn(0.0f),
    diedOn(0.0f),
    isDead(false),
    isBorn(false),
    // Fitness
    fitness(0.0f)
{
    isBorn = true;
    bornOn = time(nullptr);

    // Create body definition
    b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = position;
    bodyDef.rotation = rotation;
    bodyDef.linearDamping = 0.5f;  // Add some damping to prevent excessive movement
    bodyDef.angularDamping = 0.5f;

    // Create the body
    bodyId = b2CreateBody(worldId, &bodyDef);

    // Create circle shape for the creature
    b2Circle circle;
    circle.center = (b2Vec2){0, 0};
    circle.radius = size / 2.0f;
    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.density = 1.0f;
    shapeDef.material.friction = 0.3f;
    shapeDef.material.restitution = 0.2f;

    // Create the shape
    b2CreateCircleShape(bodyId, &shapeDef, &circle);
}

void Creature::update() {
    if (!isAlive()) return;
    // Update position and rotation from Box2D body
}

void Creature::addGenome(Genome genome) {
    this->genome = new Genome(genome);  // Create a new copy on the heap
    
    // Create default neural net params
    NeuralNetParams params;
    params.isRunTypeActive = true;
    params.shouldActivateInputs = true;
    
    // Create the neural network with the genome's neurons and links
    this->nn = std::make_unique<NeuralNet>(
        params,
        this->genome->neurons,
        this->genome->links
    );
}

void Creature::die() {
    isDead = true;
    diedOn = time(nullptr);

    if (genome) {
        genome->fitness = fitness;
    }
    // TODO: Emit death signal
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

void Creature::processHp(float delta) {
    if (hp <= 0) {
        die();
    }
}

void Creature::processAge(float delta) {
    age += delta;
}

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

std::vector<float> Creature::senseState() const {
    std::vector<float> senses;
    senses.push_back(hp / maxHp);
    senses.push_back(energy / maxEnergy);
    return senses;
}

std::vector<float> Creature::sense() const {
    std::vector<float> senses;
    const std::vector<float> state = senseState();
    // const std::vector<float> physicalState = sensePhysicalState();
    // const std::vector<float> itemsInSight = senseItemsInSight();
    
    senses.insert(senses.end(), state.begin(), state.end());
    // senses.insert(senses.end(), physicalState.begin(), physicalState.end());
    // senses.insert(senses.end(), itemsInSight.begin(), itemsInSight.end());
    return senses;
}

void Creature::act(const std::vector<float>& actions) {
    actMove(actions[0]);
    actTurn(actions[1]);
}

void Creature::actMove(const float action) {
    const float moveIntensity = Remap(action, 0, 1, -1, 1);
    if (moveIntensity < -0.2 || moveIntensity > 0.2) {
        isBodyMoving = true;
        b2Vec2 finalForce = {0, 0};
        b2Rot rotation = b2Body_GetRotation(bodyId);
        if (moveIntensity > 0) {
            finalForce = b2RotateVector(rotation, maxForce);
            finalForce = b2MulSV(moveIntensity, finalForce);
        } else {
            finalForce = b2RotateVector(rotation, maxForce);
            finalForce = b2MulSV(-1.0f * 0.2f * moveIntensity, finalForce);
        }
        b2Body_ApplyForceToCenter(bodyId, finalForce, true);
    }
}

void Creature::actTurn(const float action) {
    const float turnIntensity = Remap(action, 0, 1, -1, 1);
    if (turnIntensity < -0.2 || turnIntensity > 0.2) {
        b2Body_ApplyTorque(bodyId, turnIntensity * maxTorque, true);
    }
}

float Creature::getFitness() const {
    float fitness = 0.0;
    fitness += foodCount;
    return fitness;
}
