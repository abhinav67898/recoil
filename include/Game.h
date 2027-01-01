#pragma once
#include <raylib.h>
#include <array>
#include <vector>
#include <cstddef>
#include "Arena.h"
#include "Player.h"
#include "Bullet.h"
#include "Virus.h"
#include "HUD.h"
#include "Textures.h"

enum class GameState {
    RUNNING,
    GAME_OVER,
    PAUSED,
    MAIN_MENU,
    SETTINGS,
    HOW_TO_PLAY,
    DEV_DEBUG
};

struct SFX {
    Sound playerDie{};
    Sound playerHit{};
    Sound playerMove{};
    Sound recoil{};
    Sound shoot{};
    Sound virusDeath{};
};

struct Game {
    GameState gameState = GameState::MAIN_MENU;
    int WINDOW_WIDTH = 1280;
    int WINDOW_HEIGHT = 720;
    int TARGET_FPS = 60;
    Arena arena;
    Player player;
    std::vector<Bullet> bullets;
    float spawnTimer = 0.0f;
    float clock = 0.0f;
    std::vector<Virus> viruses;
    int score = 0;
    int highScore = 0;
    // std::vector<Button> mainmenuButtons;
    Button playButton;
    Button howtoPlayButton;
    Button settingsButton;
    Button resumeButton;
    Button restartButton;
    Button mainMenuButton;
    float deathTimer = 0;
    SFX sfx;
    Textures textures;
};

void initializeGame(Game& game);
void updateAndDrawGame(Game& game, float dt);
bool checkPlayerToVirusCollision(Game& game);
void resetGame(Game& game);

//AUDIO CODE
void loadAudioEffects(Game& game);
bool validateAudioEffects(Game& game);
void unloadSFX(Game& game);

//Textures
