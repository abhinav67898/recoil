#include <raylib.h>
#include <array>
#include <vector>
#include <algorithm>
#include <raymath.h>
#include "Player.h"
#include "Bullet.h"
#include "Arena.h"
#include "Virus.h"
#include "Game.h"

void updateBullet(Game& game, const Arena& arena, Player& player, std::vector<Bullet>& bullets, float dt) {
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Bullet bullet;
        bullet.position = player.position;
        Vector2 direction = Vector2Normalize(Vector2Subtract(GetMousePosition(), player.position));
        Vector2 velocity = Vector2Scale(direction, 600.0f);
        bullet.alive = true;
        bullet.velocity = velocity;
        bullets.push_back(bullet);
        PlaySound(game.sfx.shoot);
        PlaySound(game.sfx.recoil);
        player.recoilVelocity = Vector2Add(player.recoilVelocity, Vector2Scale(direction, -250.0f));
    }
    for(std::size_t i = 0; i < bullets.size(); i++) {
        bullets[i].position += bullets[i].velocity * dt;
        if((Vector2Distance(arena.center, bullets[i].position)) > arena.innerRadius) {
            bullets[i].alive = false;
        }
    }
    bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](const Bullet& b){return !b.alive;}), bullets.end());
}

void drawBullet(const Bullet& bullet) {
    DrawCircleV(bullet.position, bullet.radius, BLACK);
}

void handleBulletHits(Game& game, std::vector<Virus>& viruses, std::vector<Bullet>& bullets, int& score) {
    for(std::size_t i = 0; i < bullets.size(); i ++) {
        for(std::size_t j = 0; j < viruses.size(); j++) {
            if(viruses[j].virusState != VirusState::ALIVE) { continue; }
            if(CheckCollisionCircles(bullets[i].position, bullets[i].radius, viruses[j].position, viruses[j].radius)) {
                viruses[j].virusState = VirusState::DYING;
                    viruses[j].currentFrame = 0;
                    viruses[j].frameTimer = 0.0f;
                    viruses[j].virusStateTimer = 0.0f;
                bullets[i].alive = false;
                PlaySound(game.sfx.virusDeath);
                score++;
                break;
            }
        }
    }
    bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](const Bullet& bullet){return !bullet.alive;}), bullets.end());
    viruses.erase(std::remove_if(viruses.begin(), viruses.end(), [](const Virus& virus){return (virus.virusState == VirusState::DEAD);}), viruses.end());
}