#include <raylib.h>
#include <array>
#include <cstddef>
#include <cstdio>
#include <array>

#include "Textures.h"

void loadAllTextures(Textures& texture) {
    loadTextures(texture.playerDeath, "assets/Sprites/Player/PlayerDeath/");
    loadTextures(texture.playerHit, "assets/Sprites/Player/PlayerHit/");
    loadTextures(texture.playerIdle, "assets/Sprites/Player/PlayerIdle/");

    loadTextures(texture.bullet, "assets/Sprites/Bullet/");
    
    loadTextures(texture.virusSmallBase, "assets/Sprites/Virus/VirusSmall/VirusSmallBase/");
    loadTextures(texture.virusSmallDeath, "assets/Sprites/Virus/VirusSmall/VirusSmallDeath/");

    loadTextures(texture.virusNormalBase, "assets/Sprites/Virus/VirusNormal/VirusNormalBase/");
    loadTextures(texture.virusNormalDeath, "assets/Sprites/Virus/VirusNormal/VirusNormalDeath/");

    loadTextures(texture.virusGiantBase, "assets/Sprites/Virus/VirusGiant/VirusGiantBase/");
    loadTextures(texture.virusGiantDeath, "assets/Sprites/Virus/VirusGiant/VirusGiantDeath/");
};

void unloadAllTextures(Textures& texture) {
    unloadTextures(texture.playerDeath);
    unloadTextures(texture.playerHit);
    unloadTextures(texture.playerIdle);

    unloadTextures(texture.bullet);

    unloadTextures(texture.virusSmallBase);
    unloadTextures(texture.virusSmallDeath);
    unloadTextures(texture.virusNormalBase);
    unloadTextures(texture.virusNormalDeath);
    unloadTextures(texture.virusGiantBase);
    unloadTextures(texture.virusGiantDeath);
}