#include <raylib.h>
#include <array>
#include <vector>
#include "Arena.h"
#include "Player.h"
#include "Bullet.h"
#include "Virus.h"
#include "Game.h"
#include "HUD.h"

void initializeGame(Game& game) {
    InitWindow(game.WINDOW_WIDTH, game.WINDOW_HEIGHT, "Recoil");
    SetTargetFPS(game.TARGET_FPS);
    
    game.arena = {{640, 360}, 320.0f, Color{255, 228, 225, 255}};
    game.player = {game.arena.center, 15.0f, 250.0f, RED};  
}

void updateGame(Game& game, float dt) {
    switch(game.gameState) {
        case GameState::DEV_DEBUG:
        case GameState::GAME_OVER: {
            if(IsKeyPressed(KEY_R)) {
                resetGame(game);
            }
            if(IsKeyPressed(KEY_M)) {
                resetGame(game);
                game.gameState = GameState::MAIN_MENU;
            }
            return;
        }
        case GameState::RUNNING: {
            if(checkPlayerToVirusCollision(game)) {
                game.gameState = GameState::GAME_OVER;
                return;
            }
            updatePlayer(game.player, game.arena, dt);
            updateBullet(game.arena, game.player, game.bullets, dt);
            updateVirus(game.arena, game.player, game.viruses, dt, game.spawnTimer, game.clock);
            handleBulletHits(game.viruses, game.bullets);
            return;
        }
        case GameState::MAIN_MENU: {
            updateButton(game.playButton);
            updateButton(game.settingsButton);
            updateButton(game.howtoPlayButton);
            if(game.playButton.isPressed) {
                game.gameState = GameState::RUNNING;
            }
        }
        default:
            return;
    }
}

void drawGame(Game& game) {
    BeginDrawing();
        ClearBackground(BLACK);
        DrawFPS(20,20);
        drawArena(game.arena);
        drawPlayer(game.player);
        for(int i = 0; i < game.bullets.size(); i++) {
            drawBullet(game.bullets[i]);
        }
        for(int i = 0; i < game.viruses.size(); i++) {
            drawVirus(game.viruses[i]);
        }
        drawHUD(game);
    EndDrawing();
}

void resetGame(Game& game) {
    game.gameState = GameState::RUNNING;
    game.bullets.clear();
    game.viruses.clear();
    game.player = {game.arena.center, 15.0f, 250.0f, RED};
    game.clock = 0.0f;
    game.spawnTimer = 0.0f;
    game.score = 0;
}

bool checkPlayerToVirusCollision(Game& game) {
    for(std::size_t i = 0; i < game.viruses.size(); i++) {
        if(CheckCollisionCircles(game.player.position, game.player.radius, game.viruses[i].position, game.viruses[i].radius)) {
            return true;
        }
    }
    return false;
}