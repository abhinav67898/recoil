#include <raylib.h>
#include <array>
#include <vector>
#include <raymath.h>
#include "Player.h"
#include "Bullet.h"

void updateBullet(const Player& player, std::vector<Bullet>& bullets, float dt) {
    
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Bullet bullet;
        bullet.position = player.position;
        Vector2 direction = Vector2Normalize(Vector2Subtract(GetMousePosition(), player.position));
        Vector2 velocity = Vector2Scale(direction, 600.0f);
        bullet.alive = true;
        bullet.velocity = velocity;
        bullets.push_back(bullet);
    }
    for(int i = 0; i < bullets.size(); i++) {
        bullets[i].position += bullets[i].velocity * dt;
    }
}

void drawBullet(const Bullet& bullet) {
    DrawCircleV(bullet.position, bullet.radius, BLACK);
}