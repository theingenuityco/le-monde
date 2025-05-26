#pragma once

#include "object.hpp"

class Ball : public Object {
    public:
        int x;
        int y;
        int radius;
        Ball(int x, int y, int radius);
        void update() override;
        void draw() override;
};
