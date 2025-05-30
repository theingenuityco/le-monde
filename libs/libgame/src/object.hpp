#pragma once

class Object {
    public:
        int objectId;
        virtual void update() = 0;
        virtual void draw() = 0;
        virtual ~Object() = default;
};
