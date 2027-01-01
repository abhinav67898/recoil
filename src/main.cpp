#include <raylib.h>
#include "Game.h"
#include "Textures.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

Game game;
int highScore = 0;

void runFrame() {
    float dt = GetFrameTime();
    highScore = game.highScore;
    updateAndDrawGame(game, dt);
    if(IsKeyPressed(KEY_ESCAPE)) {
        if(game.gameState == GameState::RUNNING) {
            game.gameState = GameState::PAUSED;
        } else if(game.gameState == GameState::PAUSED) {
            game.gameState = GameState::RUNNING;    
        }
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

    unloadSFX(game);
    CloseAudioDevice();
    unloadAllTextures(game.textures);
    CloseWindow();
    return 0;
}