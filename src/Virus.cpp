#include <raylib.h>
#include <raymath.h>
#include <vector>
#include <cmath>
#include "Arena.h"
#include "Player.h"
#include "Virus.h"
#include "Textures.h"

void spawnVirus(const Arena& arena, std::vector<Virus>& viruses, VirusVariants virusVariant) {
    Virus virus;
    switch(virusVariant) {
        case VirusVariants::SMALL:
            virus.speed = 300.0f;
            virus.radius = 5.0f;
            break;
        case VirusVariants::NORMAL:
            virus.speed = 200.0f;
            virus.radius = 10.0f;
            break;
        case VirusVariants::GIANT:
            virus.speed = 100.0f;
            virus.radius = 20.0f;
            break;
        case VirusVariants::COLLOSAL:
            virus.speed = 50.0f;
            virus.radius = 40.0f;
            break;
        default:
            break;
    }
    float randAng = GetRandomValue(0, 359) * DEG2RAD; 
    float posX = arena.center.x + cos(randAng) * (arena.innerRadius - virus.radius);
    float posY = arena.center.y + sin(randAng) * (arena.innerRadius - virus.radius);
    virus.position = {posX, posY};
    virus.type = virusVariant;
    viruses.push_back(virus);
}

void updateVirus(const Arena& arena, const Player& player, std::vector<Virus>& viruses, float& dt, float& spawnTimer, float& clock) {
    clock += dt;
    spawnTimer += dt;
    if(spawnTimer > 1.0f) {
        spawnTimer = 0.0f;
        spawnVirus(arena, viruses, VirusVariants::NORMAL);
    }
    if(clock > 10.0f) {
        clock = 0.0f;
        spawnVirus(arena, viruses, VirusVariants::SMALL);
    }

    for(std::size_t i = 0; i < viruses.size(); i++) {
        switch(viruses[i].virusState) {
            case VirusState::ALIVE: {
                int totalFrames = 0;
                viruses[i].frameTimer += dt;
                switch(viruses[i].type) {
                    case VirusVariants::SMALL: {
                        totalFrames = 4;
                        break;
                    }
                    case VirusVariants::NORMAL: {
                        totalFrames = 9;
                        break;
                    }
                    case VirusVariants::GIANT: {
                        totalFrames = 8;
                        break;
                    }
                }
                if(viruses[i].frameTimer > 0.05) {
                    viruses[i].frameTimer = 0.0f;
                    viruses[i].currentFrame++;
                    if(viruses[i].currentFrame == totalFrames) {
                        viruses[i].currentFrame = 0;
                    }
                }
        
                Vector2 direction = Vector2Normalize(Vector2Subtract(player.position, viruses[i].position));
                viruses[i].position = Vector2Add(viruses[i].position, (direction * viruses[i].speed * dt));
                break;
            }
            case VirusState::DYING: {
                int deathFrames = 0;
                switch(viruses[i].type) {
                    case VirusVariants::SMALL: {
                        deathFrames = 3;
                        break;
                    }
                    case VirusVariants::NORMAL: {
                        deathFrames = 4;
                        break;
                    }
                    case VirusVariants::GIANT: {
                        deathFrames = 3;
                        break;
                    }
                }
                viruses[i].frameTimer += dt;
                if(viruses[i].frameTimer > 0.05f) {
                    viruses[i].frameTimer = 0.0f;
                    if(viruses[i].currentFrame != deathFrames - 1) {
                        viruses[i].currentFrame++;
                    } else {
                        viruses[i].virusState = VirusState::LINGERING;
                        viruses[i].virusStateTimer = 0.0f;
                    }
                }
                break;
            }
            case VirusState::LINGERING: {
                viruses[i].virusStateTimer += dt;
                if(viruses[i].virusStateTimer > 1.0f) {
                    viruses[i].virusState = VirusState::FADING;
                    viruses[i].virusStateTimer  = 0.0f;
                }
                break;
            }
            case VirusState::FADING: {
                viruses[i].virusStateTimer += dt;
                if(viruses[i].virusStateTimer > 0.5f) {
                    viruses[i].virusState = VirusState::DEAD;
                    viruses[i].virusStateTimer  = 0.0f;
                }
                break;
            }
        }
    }

    //collision stuff
    for(std::size_t i = 0; i < viruses.size(); i++) {
        if(viruses[i].virusState != VirusState::ALIVE){
            continue;
        }
        for(std::size_t j = i + 1; j < viruses.size(); j++) {
            if(viruses[j].virusState != VirusState::ALIVE){
                continue;
            }
            Vector2 offset = Vector2Subtract(viruses[i].position, viruses[j].position);
            float distanceBetweenViruses = Vector2Length(offset);
            float minimumDistance = viruses[i].radius + viruses[j].radius;
            if(distanceBetweenViruses < minimumDistance) {
                float overlappingDistance = minimumDistance - distanceBetweenViruses + 1.0f;
                Vector2 pushDirection = Vector2Normalize(offset);
                viruses[i].position += Vector2Scale(pushDirection, overlappingDistance/2.0f);
                viruses[j].position -= Vector2Scale(pushDirection, overlappingDistance/2.0f);
            }
        }
    }
};

void drawVirus(const Virus& virus, const Textures& textures) {
    const Texture2D* texture = nullptr;
    bool isAlive = virus.virusState == VirusState::ALIVE;
    int frame = virus.currentFrame;

    switch(virus.type) {
        case VirusVariants::SMALL:
            texture = isAlive ? &textures.virusSmallBase[frame] : &textures.virusSmallDeath[frame];
            break;
        case VirusVariants::NORMAL:
            texture = isAlive ? &textures.virusNormalBase[frame] : &textures.virusNormalDeath[frame];
            break;
        case VirusVariants::GIANT:
            texture = isAlive ? &textures.virusGiantBase[frame] : &textures.virusGiantDeath[frame];
            break;
        default:
            break;
    }

    if(texture == nullptr) {
        DrawCircleV(virus.position, virus.radius, virus.color);
        return;
    }

    Color tint = WHITE;
    if(virus.virusState == VirusState::FADING) {
        tint = Fade(WHITE, 1.0f - virus.virusStateTimer / 0.5f);
    }

    float size = virus.radius * 3;
    Rectangle source = {0, 0, static_cast<float>(texture->width), static_cast<float>(texture->height)};
    Rectangle dest = {virus.position.x, virus.position.y, size, size};
    DrawTexturePro(*texture, source, dest, {size / 2.0f, size / 2.0f}, 0.0f, tint);
}