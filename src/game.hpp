#pragma once

#include <map>
#include <memory>

#include "object.hpp"
#include "raylib.h"
#include "raymath.h"

class Game
{
    public:
        Camera2D camera;
        
        size_t numObjects;
        std::map<int, std::unique_ptr<Object>> objects;
        
        Game();

        void addObject(std::unique_ptr<Object> object);
        void removeObject(int objectId);

        void update();
        void updateCamera();
        
        void draw();
        void start();
};