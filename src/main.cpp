#include <raylib.h>

#ifdef __EMSCRIPTEN__
    #include <emscripten.h>
#endif

namespace {
    constexpr int WINDOW_WIDTH = 1280;
    constexpr int WINDOW_HEIGHT = 720;
    constexpr int TARGET_FPS = 60;  
}

void runFrame() {
    BeginDrawing();
        ClearBackground(WHITE);
        DrawFPS(20, 20);
    EndDrawing();
}

int main() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "RECOIL");
    SetTargetFPS(TARGET_FPS);

    #ifdef __EMSCRIPTEN__
        emscripten_set_main_loop(runFrame, 0, 1);
    #else

    SetTargetFPS(TARGET_FPS);
    while(!WindowShouldClose()) {
        runFrame();
    }
    #endif

    CloseWindow();
    return 0;
}