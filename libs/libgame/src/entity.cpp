#include "entity.hpp"

int Entity::entityIdCounter = 0;

Entity::Entity(EntityType entityType)
    : entityType(entityType), entityId(entityIdCounter++) {}
