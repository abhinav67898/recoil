#include <raylib.h>
#include <array>
#include <vector>
#include "Arena.h"
#include "Player.h"
#include "Bullet.h"
#include "Virus.h"

#ifdef __EMSCRIPTEN__
    #include <emscripten.h>
#endif

namespace {
    constexpr int WINDOW_WIDTH = 1280;
    constexpr int WINDOW_HEIGHT = 720;
    constexpr int TARGET_FPS = 60;  

    Arena arena = {
        {640, 360},
        320.0f, //inner radius
        Color{255, 228, 225, 255}, //inner color
    };

    Player player= {
        arena.center,
        15.0f,
        250.0f,
        RED
    };

    std::vector<Bullet> bullets;

    float spawnTimer = 0.0f;
    float clock = 0.0f;
    std::vector<Virus> viruses;

    bool gameOver = false;
}

void runFrame() {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawFPS(20, 20);
    drawArena(arena);
    drawPlayer(player);
    for(int i = 0; i < bullets.size(); i++) {
        drawBullet(bullets[i]);
    }
    for(int i = 0; i < viruses.size(); i++) {
        drawVirus(viruses[i]);
    }
    if(!gameOver) {
        for(std::size_t i = 0; i < viruses.size(); i++) {
            if(CheckCollisionCircles(player.position, player.radius, viruses[i].position, viruses[i].radius)) {
                gameOver = true;
            }
        }
        float dt = GetFrameTime();
        updatePlayer(player, arena, dt);
        updateBullet(arena, player, bullets, dt);
        updateVirus(arena, player, viruses, dt, spawnTimer, clock);
        handleBulletHits(viruses, bullets);
    } else {
        if(IsKeyPressed(KEY_R)) {
            gameOver = false;
            bullets.clear();
            viruses.clear();
            player = {arena.center, 15.0f, 250.0f, RED};
            clock = 0.0f;
            spawnTimer = 0.0f;
        }
    }
    EndDrawing();
}

int main() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "RECOIL");
    SetTargetFPS(TARGET_FPS);

    #ifdef __EMSCRIPTEN__
        emscripten_set_main_loop(runFrame, 0, 1);
    #else

    while(!WindowShouldClose()) {
        runFrame();
    }
    #endif

    CloseWindow();
    return 0;
}