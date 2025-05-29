#pragma once

#include "object.hpp"
#include "raylib.h"
#include "box2d/box2d.h"

class Ball : public Object {
    public:
        int x;
        int y;
        float radius;
        b2WorldId worldId;
        Ball(int x, int y, float radius, b2WorldId worldId);
        void update() override;
        void draw() override;
    private:
        b2BodyId bodyId;
};
