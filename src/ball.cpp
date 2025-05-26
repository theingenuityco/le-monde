#include "raylib.h"
#include "ball.hpp"

Ball::Ball(int x, int y, int radius) : x(x), y(y), radius(radius) {}

void Ball::update() {
    // TODO: Implement ball update
}

void Ball::draw() {
    DrawCircle(x, y, radius, RED);
}
