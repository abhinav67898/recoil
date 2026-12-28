#pragma once 
#include <raylib.h>

struct Arena {
    Vector2 center;
    float innerRadius;
    Color innerColor;
};

void drawArena(const Arena& arena);