#pragma once
#include <raylib.h>
#include "Player.h"

struct Bullet {
    Vector2 position;
    float radius = 2.0f;
    bool alive;
    Vector2 velocity;
};

void updateBullet(const Player& player, std::vector<Bullet>& bullets, float dt);
void drawBullet(const Bullet& bullet);