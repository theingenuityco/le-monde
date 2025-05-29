#include "world.hpp"
#include <stdio.h>
#include <stdexcept>

World::World(Vector2 position, Vector2 size) : Object() {
    if (size.x < 0) {
        throw std::invalid_argument("World size x must be positive");
    }
    if (size.y < 0) {
        throw std::invalid_argument("World size y must be positive");
    }
    this->position = position;
    this->size = size;

    b2WorldDef worldDef = b2DefaultWorldDef();
    worldDef.gravity = (b2Vec2){40.0f, 98.1f};
    b2worldId = b2CreateWorld(&worldDef);
    // b2World_EnableSleeping(b2worldId, true);
}

void World::update() {
    b2World_Step(b2worldId, 1.0f / 60.0f, 8);
}

void World::draw() {
    DrawRectangle(position.x, position.y, size.x, size.y, LIGHTGRAY);
}
