#pragma once 
#include <raylib.h>
#include "Arena.h"
#include "Player.h"

struct Game;

struct Button {
    float width = 400.0f;
    float height = 90.0f;
    Vector2 position;
    Color backgroundColor = WHITE;
    Color textColor = BLACK;
    Color strokeColor = BLACK;
    const char* text = "";
    int fontSize = 36;
    float outlineOffset = 12.0f;
    bool isHovered = false;
    bool isPressed = false;
};


void drawHUD(Game& game);
void drawMainMenuHUD(Game& game);
void drawGameOverHUD(Game& game);
void drawPausedMenuHUD(Game& game);
void drawRunningHUD(Game& game);
void drawButton(const Button& button);
void updateButton(Button& button);

// void drawButton(const char* text, Vector2 position, float width, float height, int fontSize, Color backgroundColor, Color textColor, bool hovered, bool pressed);