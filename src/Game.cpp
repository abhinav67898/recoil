#include <raylib.h>
#include <array>
#include <vector>
#include <iostream>
#include "Arena.h"
#include "Player.h"
#include "Bullet.h"
#include "Virus.h"
#include "Game.h"
#include "HUD.h"
#include "Textures.h"

void initializeGame(Game& game) {
    InitWindow(game.WINDOW_WIDTH, game.WINDOW_HEIGHT, "Recoil");
    loadAllTextures(game.textures);
    InitAudioDevice();
    SetTargetFPS(game.TARGET_FPS);
    loadAudioEffects(game);
    if(!validateAudioEffects(game)) {
        TraceLog(LOG_ERROR, "Some audio effects failed to load!");
    }
    
    game.arena = {{640, 360}, 320.0f, Color{255, 228, 225, 255}};
    game.player = {game.arena.center, 15.0f, 250.0f, RED};  
}

void updateAndDrawGame(Game& game, float dt) {
    BeginDrawing();
        ClearBackground(BLACK);
        switch(game.gameState) {
            case GameState::GAME_OVER: {
                game.deathTimer += dt;
                if(game.deathTimer > 1.0) {
                    drawArena(game.arena);
                    drawPlayer(game.player);
                    for(int i = 0; i < game.bullets.size(); i++) {
                        drawBullet(game.bullets[i]);
                    }
                    for(int i = 0; i < game.viruses.size(); i++) {
                        drawVirus(game.viruses[i], game.textures);
                    }   
                    drawHUD(game);
    
                    updateButton(game.restartButton);
                        if(game.restartButton.isPressed) {
                            resetGame(game);
                            game.gameState = GameState::RUNNING;
                        }
                    updateButton(game.mainMenuButton);
                        if(game.mainMenuButton.isPressed) {
                            resetGame(game);
                            game.gameState = GameState::MAIN_MENU;
                        }
                }
                break;
            }
            case GameState::RUNNING: {
                drawArena(game.arena);
                drawPlayer(game.player);
                for(int i = 0; i < game.bullets.size(); i++) {
                    drawBullet(game.bullets[i]);
                }
                for(int i = 0; i < game.viruses.size(); i++) {
                    drawVirus(game.viruses[i], game.textures);
                }
                drawHUD(game);

                if(checkPlayerToVirusCollision(game)) {
                    game.gameState = GameState::GAME_OVER;
                    break;
                }
                updatePlayer(game.player, game.arena, dt);
                updateBullet(game, game.arena, game.player, game.bullets, dt);
                updateVirus(game.arena, game.player, game.viruses, dt, game.spawnTimer, game.clock);
                handleBulletHits(game, game.viruses, game.bullets, game.score);   
                break;
            }
            case GameState::MAIN_MENU: {
                drawHUD(game);

                updateButton(game.playButton);
                updateButton(game.settingsButton);
                updateButton(game.howtoPlayButton);
                if(game.playButton.isPressed) {
                    game.gameState = GameState::RUNNING;
                }
                break;
            }
            case GameState::PAUSED: {
                drawArena(game.arena);
                drawPlayer(game.player);
                for(int i = 0; i < game.bullets.size(); i++) {
                    drawBullet(game.bullets[i]);
                }
                for(int i = 0; i < game.viruses.size(); i++) {
                    drawVirus(game.viruses[i], game.textures);
                }
                drawHUD(game);

                updateButton(game.resumeButton);
                updateButton(game.restartButton);
                updateButton(game.mainMenuButton);
                if(game.resumeButton.isPressed) {
                    game.gameState = GameState::RUNNING;
                }
                if(game.mainMenuButton.isPressed) {
                    resetGame(game);
                    game.gameState = GameState::MAIN_MENU;
                }
                if(game.restartButton.isPressed) {
                    resetGame(game);
                    game.gameState = GameState::RUNNING;
                }
                break;
            }
            default:
                break;
        }
    EndDrawing();
}

void resetGame(Game& game) {
    game.gameState = GameState::RUNNING;
    game.bullets.clear();
    game.viruses.clear();
    game.player = {game.arena.center, 15.0f, 250.0f, RED};
    game.clock = 0.0f;
    game.spawnTimer = 0.0f;
    game.highScore = std::max(game.highScore, game.score);
    game.score = 0;
    game.deathTimer = 0.0f;
}

bool checkPlayerToVirusCollision(Game& game) {
    for(std::size_t i = 0; i < game.viruses.size(); i++) {
        if(game.viruses[i].virusState != VirusState::ALIVE) {continue;}
        if(CheckCollisionCircles(game.player.position, game.player.radius, game.viruses[i].position, game.viruses[i].radius)) {
            PlaySound(game.sfx.playerDie);
            return true;
        }
    }
    return false;
}

void loadAudioEffects(Game& game) {
    game.sfx.playerDie = LoadSound("assets/audio/player_die.wav");
    game.sfx.playerHit = LoadSound("assets/audio/player_hit.wav");
    game.sfx.playerMove = LoadSound("assets/audio/player_move.wav");
    game.sfx.recoil = LoadSound("assets/audio/recoil.wav");
    game.sfx.shoot = LoadSound("assets/audio/shoot.wav");
    game.sfx.virusDeath = LoadSound("assets/audio/virus_die.wav");
}

bool validateAudioEffects(Game& game) {
    return (
        IsSoundValid(game.sfx.playerDie) &&  
        IsSoundValid(game.sfx.playerHit) &&  
        IsSoundValid(game.sfx.playerMove) &&  
        IsSoundValid(game.sfx.recoil) &&  
        IsSoundValid(game.sfx.shoot) &&  
        IsSoundValid(game.sfx.virusDeath) 
    );
}

void unloadSFX(Game& game) {
    UnloadSound(game.sfx.playerDie);
    UnloadSound(game.sfx.playerHit);
    UnloadSound(game.sfx.playerMove);
    UnloadSound(game.sfx.recoil);
    UnloadSound(game.sfx.shoot);
    UnloadSound(game.sfx.virusDeath);
}