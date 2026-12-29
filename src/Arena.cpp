#include "Arena.h"
#include <raylib.h>

void drawArena(const Arena& arena) {
    int segments =  100;
    float layerThickness = 1.0f;
    int totalLayers = 15;

    DrawCircleSector(arena.center, arena.innerRadius, 0.0f, 360.0f, segments, arena.innerColor);
    for(int i = 0; i < totalLayers; i++) {
        float strength = static_cast<float>(totalLayers - i)/totalLayers;
        DrawRing(arena.center, arena.innerRadius + (i*layerThickness), arena.innerRadius + (i*layerThickness) + layerThickness, 0.0f, 360.0f, segments, Fade(arena.innerColor, strength * 0.6f));
    }
};