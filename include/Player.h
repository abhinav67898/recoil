#pragma once
#include <raylib.h>

#include "Arena.h"

struct Player {
    Vector2 position;
    float radius;
    float speed;
    Color color;
    Vector2 recoilVelocity = {0.0f, 0.0f};
};

void updatePlayer(Player& player, const Arena& arena, float dt);
void drawPlayer(const Player& player);