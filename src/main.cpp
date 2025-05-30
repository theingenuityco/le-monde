#include <memory>
#include "game.hpp"
#include "ball.hpp"
#include "wall.hpp"
#include "world.hpp"

int main() {
    Game game;
    World world({100, 100}, {400, 400});
    Ball ball(200, 200, 20.0f, world.b2worldId);

    float thickness = 10.0f;

    // Create walls
    Wall wall1({world.position.x, world.position.y}, {thickness, world.size.y}, world.b2worldId);  // Left
    Wall wall2({world.position.x + thickness, world.position.y}, {world.size.x - (thickness * 2), thickness}, world.b2worldId);   // Top
    Wall wall3({world.position.x + world.size.x - thickness, world.position.y}, {thickness, world.size.y}, world.b2worldId);  // Right
    Wall wall4({world.position.x + thickness, world.position.y + world.size.y - thickness}, {world.size.x - (thickness * 2), thickness}, world.b2worldId);  // Bottom

    // Set camera bounds based on world dimensions
    game.gameCamera.setBoundsFromWorld(world.position, world.size);
    game.gameCamera.enableBounds(true);

    game.addObject(std::make_unique<World>(world));
    game.addObject(std::make_unique<Wall>(wall1));
    game.addObject(std::make_unique<Wall>(wall2));
    game.addObject(std::make_unique<Wall>(wall3));
    game.addObject(std::make_unique<Wall>(wall4));
    game.addObject(std::make_unique<Ball>(ball));
    game.start();
    return 0;
}
