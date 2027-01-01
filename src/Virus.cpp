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
    if(spawnTimer > 1.5f) {
        spawnTimer = 0.0f;
        spawnVirus(arena, viruses, VirusVariants::NORMAL);
    }
    if(clock > 10.0f) {
        clock = 0.0f;
        spawnVirus(arena, viruses, VirusVariants::SMALL);
    }

    for(std::size_t i = 0; i < viruses.size(); i++) {
        viruses[i].frameTimer += dt;
        int totalFrames = 0;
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
    }
    for(std::size_t i = 0; i < viruses.size(); i++) {
        for(std::size_t j = i + 1; j < viruses.size(); j++) {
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
    float textureWidth = 0.0f;
    float textureHeight = 0.0f;
    switch(virus.type) {
        case VirusVariants::SMALL: {
            texture = &textures.virusSmallBase[virus.currentFrame];
            break;
        }
        case VirusVariants::NORMAL: {
            texture = &textures.virusNormalBase[virus.currentFrame];
            break;
        }
        case VirusVariants::GIANT: {
            texture = &textures.virusGiantBase[virus.currentFrame];
            break;
        }
    }
    if(texture != nullptr) {
        textureWidth = texture->width;
        textureHeight = texture->height;
        float virusSize = virus.radius * 3;
        Rectangle srcRect = {0, 0, textureWidth, textureHeight};
        Rectangle destRec = {virus.position.x, virus.position.y,virusSize, virusSize};
        DrawTexturePro(*texture, srcRect, destRec, {(virusSize)/2.0f,(virusSize)/2.0f}, 0.0f, WHITE);
        // DrawCircleLines(virus.position.x, virus.position.y, virus.radius, RED);
    } else {
        DrawCircleV(virus.position, virus.radius, virus.color);
    }
}