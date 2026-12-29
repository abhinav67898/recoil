#include <raylib.h>
#include <array>
#include <vector>
#include "Arena.h"
#include "Player.h"
#include "Bullet.h"
#include "Virus.h"
#include "Game.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

Game game;

void runFrame() {
    float dt = GetFrameTime();
    drawGame(game);
    updateGame(game, dt);
}

int main() {
    initializeGame(game);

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