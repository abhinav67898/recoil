#pragma once 
#include <raylib.h>
#include <raymath.h>
#include <vector>
#include "Arena.h"
#include "Player.h"
#include "Textures.h"

enum class VirusVariants {
    SMALL,
    NORMAL,
    GIANT,
    COLLOSAL
};

enum class VirusState {
    ALIVE,
    DYING,
    LINGERING,
    FADING,
    DEAD
};

struct Virus {
    Vector2 position;
    float radius;
    float speed;
    VirusState virusState = VirusState::ALIVE;
    float virusStateTimer = 0.0f;
    Color color = {102, 126, 44, 255};  

    VirusVariants type = VirusVariants::NORMAL; 
    int currentFrame = 0;
    float frameTimer = 0.0f;
};

void spawnVirus(const Arena& arena, std::vector<Virus>& viruses, VirusVariants virusVariant);
void updateVirus(const Arena& arena, const Player& player, std::vector<Virus>& viruses, float& dt, float& spawnTimer, float& clock);
void drawVirus(const Virus& virus, const Textures& textures);