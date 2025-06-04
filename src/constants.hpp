#pragma once

#include "box2d/box2d.h"

namespace Constants {
// World bounds - REDUCED from 8000x8000 to 4000x4000 for better performance
inline constexpr b2Vec2 WORLD_POSITION{-2000.0, -2000.0};
inline constexpr b2Vec2 WORLD_SIZE{4000.0, 4000.0};

// Tileset constants - INCREASED tile size from 8x8 to 16x16 to reduce tile
// count
inline constexpr b2Vec2 TILE_SIZE{16.0, 16.0};
inline constexpr int TILES_X = static_cast<int>(WORLD_SIZE.x / TILE_SIZE.x);
inline constexpr int TILES_Y = static_cast<int>(WORLD_SIZE.y / TILE_SIZE.y);

// Family constants
enum class Family { None, Piki, Aiko };

// Spawner constants
inline constexpr double SPAWNER_SIZE = 60.0;
inline constexpr double SPAWNER_AREA_SIZE = 500.0;

// Piki constants
inline constexpr double PIKI_ENERGY_VALUE = 20.0;
inline constexpr double PIKI_MAX_HP = 10.0;
inline constexpr double PIKI_MAX_ENERGY = 40.0;
inline constexpr double PIKI_INITIAL_ENERGY = 20.0;
inline constexpr b2Vec2 PIKI_MAX_FORCE{100.0, 0.0};
inline constexpr double PIKI_MAX_SPEED = 100.0;
inline constexpr double PIKI_MAX_TORQUE = 250.0;
inline constexpr double PIKI_MAX_TURN_SPEED = 10.0;
inline constexpr double PIKI_VISION_RANGE = 1000.0;
inline constexpr double PIKI_VISION_ANGLE = 180.0; // in degrees
inline constexpr double PIKI_SIZE = 10.0;
inline constexpr double PIKI_CLOCK_SPEED = 10.0; // in Hz

// Aiko constants
inline constexpr double AIKO_MAX_HP = 10.0;
inline constexpr double AIKO_MAX_ENERGY = 40.0;
inline constexpr double AIKO_INITIAL_ENERGY = 20.0;
inline constexpr b2Vec2 AIKO_THRUST{200.0, 0.0};
inline constexpr double AIKO_TORQUE = 100.0;
inline constexpr double AIKO_VISION_RANGE = 1200.0;
inline constexpr double AIKO_VISION_ANGLE = 120.0; // in degrees
inline constexpr double AIKO_SIZE = 12.0;
inline constexpr double AIKO_CLOCK_SPEED = 2.0; // in Hz

// Terrain constants
inline constexpr b2Vec2 TERRAIN_CELL_SIZE{10.0, 10.0};

// Plant constants
inline constexpr double PLANT_SIZE = 32.0;
inline constexpr double PLANT_MAX_HP = 10.0;
inline constexpr double PLANT_MAX_ENERGY = 100.0;
inline constexpr double PLANT_CLOCK_SPEED = 1.0; // in Hz
inline constexpr int PLANT_COLLISION_LAYER = 2;

// Fruit constants
inline constexpr double FRUIT_SIZE = 8.0;
inline constexpr double FRUIT_ENERGY = 20.0;

// Game limits
inline constexpr int MAX_FRUITS = 2000;
inline constexpr int MAX_CREATURES = 200;
} // namespace Constants