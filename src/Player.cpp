#include <raylib.h>
#include <raymath.h>
#include "Player.h"
#include "Arena.h"

void updatePlayer(Player& player, const Arena& arena) {
    float dt = GetFrameTime();

    Vector2 direction = {0,0};
    if(IsKeyDown(KEY_W)) {
        direction += {0, -1};
    }
    if(IsKeyDown(KEY_A)) {
        direction += {-1, 0};
    }
    if(IsKeyDown(KEY_S)) {
        direction += {0, 1};
    }
    if(IsKeyDown(KEY_D)) {
        direction += {1, 0};
    }
    direction = Vector2Normalize(direction);
    
    player.position.x += direction.x * player.speed * dt;
    player.position.y += direction.y * player.speed * dt;
    float distanceFromPlayerToCenter = Vector2Distance(arena.center, player.position);
    if(distanceFromPlayerToCenter > (arena.innerRadius - player.radius)) {
        player.position = arena.center;
    }
}

void drawPlayer(const Player& player) {
    DrawCircleV(player.position, player.radius, player.color);
}