#pragma once

#include <map>
#include <memory>

#include "object.hpp"
#include "camera.hpp"

class Game
{
    public:
        GameCamera gameCamera;
        
        size_t numObjects;
        std::map<int, std::unique_ptr<Object>> objects;
        
        Game();

        void addObject(std::unique_ptr<Object> object);
        void removeObject(int objectId);

        void update();
        void draw();
        void start();
};