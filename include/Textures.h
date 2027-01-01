#pragma once

#include <raylib.h>
#include <array>
#include <cstddef>
#include <cstdio>

struct Textures {
    std::array<Texture2D, 8> playerIdle{};
    std::array<Texture2D, 4> playerDeath{};
    std::array<Texture2D, 1> playerHit{};
    std::array<Texture2D, 1> bullet{};
    std::array<Texture2D, 4> virusSmallBase{};
    std::array<Texture2D, 3> virusSmallDeath{};
    std::array<Texture2D, 9> virusNormalBase{};
    std::array<Texture2D, 4> virusNormalDeath{};
    std::array<Texture2D, 8> virusGiantBase{};
    std::array<Texture2D, 3> virusGiantDeath{};
};

template <std::size_t N>
void loadTextures(std::array<Texture2D, N>& textureArray, const char* folderPath) {
    for(std::size_t i = 0; i < N; i++) {
        const char* filePath = TextFormat("%sframe%04i.png", folderPath, static_cast<int>(i));
        Texture2D textureToLoad = LoadTexture(filePath);
        if(IsTextureValid(textureToLoad)) {
            textureArray[i] = textureToLoad;
        } else {
            TraceLog(LOG_WARNING, "Textures Failed to load: %s", filePath);
        }
    }
}
void loadAllTextures(Textures& texture);
template <std::size_t N>
void unloadTextures(std::array<Texture2D, N>& textureArray) {
    for (auto& texture : textureArray) {
        if (IsTextureValid(texture)) {
            UnloadTexture(texture);
        }
    }
}
void unloadAllTextures(Textures& texture);