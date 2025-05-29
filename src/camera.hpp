#pragma once

#include "raylib.h"
#include "raymath.h"

class GameCamera {
public:
    Camera2D camera;

    GameCamera();
    void update();
    void setTarget(Vector2 target);
    void setZoom(float zoom);
}; 