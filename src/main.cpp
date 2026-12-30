#include <raylib.h>
#include "Game.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

Game game;

void runFrame() {
    float dt = GetFrameTime();
    updateAndDrawGame(game, dt);
    if(IsKeyPressed(KEY_ESCAPE)) {
        game.gameState = GameState::PAUSED;
    }
}

int main() {
    initializeGame(game);
    SetExitKey(KEY_NULL);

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