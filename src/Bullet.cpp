#include <raylib.h>
#include <array>
#include <vector>
#include <algorithm>
#include <raymath.h>
#include "Player.h"
#include "Bullet.h"
#include "Arena.h"

void updateBullet(const Arena& arena, Player& player, std::vector<Bullet>& bullets, float dt) {
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Bullet bullet;
        bullet.position = player.position;
        Vector2 direction = Vector2Normalize(Vector2Subtract(GetMousePosition(), player.position));
        Vector2 velocity = Vector2Scale(direction, 600.0f);
        bullet.alive = true;
        bullet.velocity = velocity;
        bullets.push_back(bullet);
        player.recoilVelocity = Vector2Add(player.recoilVelocity, Vector2Scale(direction, -250.0f));
    }
    for(std::size_t i = 0; i < bullets.size(); i++) {
        bullets[i].position += bullets[i].velocity * dt;
        if((Vector2Distance(arena.center, bullets[i].position)) > arena.innerRadius) {
            bullets[i].alive = false;
        }
    }
    bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](const Bullet& b){return !b.alive;}), bullets.end());
}

void drawBullet(const Bullet& bullet) {
    DrawCircleV(bullet.position, bullet.radius, BLACK);
}