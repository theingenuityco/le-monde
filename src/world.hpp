#include "object.hpp"
#include "raylib.h"
#include "box2d/box2d.h"

class World: public Object {
    public:
        Vector2 position;
        Vector2 size;
        b2WorldId b2worldId;
        World(Vector2 position, Vector2 size);
        void update();
        void draw();
};
