#pragma once
#include <raylib.h>
#include "Player.h"
#include "Arena.h"

struct Bullet {
    Vector2 position;
    float radius = 2.0f;
    bool alive;
    Vector2 velocity;
};

void updateBullet(const Arena& arena, const Player& player, std::vector<Bullet>& bullets, float dt);
void drawBullet(const Bullet& bullet);