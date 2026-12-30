#pragma once
#include <raylib.h>
#include <vector>
#include "Player.h"
#include "Arena.h"
#include "Virus.h"

struct Game;

struct Bullet {
    Vector2 position;
    float radius = 2.0f;
    bool alive;
    Vector2 velocity;
};

void updateBullet(Game& game, const Arena& arena, Player& player, std::vector<Bullet>& bullets, float dt);
void drawBullet(const Bullet& bullet);
void handleBulletHits(Game& game, std::vector<Virus>& viruses, std::vector<Bullet>& bullets, int& score);