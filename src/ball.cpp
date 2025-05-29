#include "ball.hpp"

Ball::Ball(int x, int y, float radius, b2WorldId worldId) : radius(radius) {
    b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = (b2Vec2){static_cast<float>(x), static_cast<float>(y)};
    bodyId = b2CreateBody(worldId, &bodyDef);

    b2Circle circle = {};
    circle.radius = radius;
    b2ShapeDef shapeDef = b2DefaultShapeDef();
    b2ShapeId shapeId = b2CreateCircleShape(bodyId, &shapeDef, &circle);
    b2Shape_SetRestitution(shapeId, 1.4f);
}

void Ball::update() {
    b2Vec2 position = b2Body_GetPosition(bodyId);
    x = position.x;
    y = position.y;
}

void Ball::draw() {
    DrawCircle(x, y, radius, RED);
}
