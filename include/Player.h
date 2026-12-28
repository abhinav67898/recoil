#pragma once
#include <raylib.h>

#include "Arena.h"

struct Player {
    Vector2 position;
    float radius;
    float speed;
    Color color;
};

void updatePlayer(Player& player, const Arena& arena, float dt);
void drawPlayer(const Player& player);