#include <raylib.h>
#include "HUD.h"
#include "Arena.h"
#include "Player.h"
#include "Game.h"

void drawHUD(Game& game) {
    switch(game.gameState) {
        case GameState::MAIN_MENU:
            drawMainMenuHUD(game);
            return;
        default:
            return;
    }
}

void drawMainMenuHUD(Game& game) {
    //For temprorary add a white bg
    ClearBackground(WHITE);

    float buttonWidth = 400.0f;
    float buttonHeight = 90.0f;
    float gap = 40.0f;
    float buttonPositionX = (GetScreenWidth() - buttonWidth)/2.0f;

    game.playButton.position = {buttonPositionX, 165.0f};
    game.playButton.text = "PLAY";
    drawButton(game.playButton);

    game.howtoPlayButton.position = {buttonPositionX, 165.0f + buttonHeight + gap};
    game.howtoPlayButton.text = "HOW TO PLAY";
    drawButton(game.howtoPlayButton);
    
    game.settingsButton.position = {buttonPositionX, 165.0f + (buttonHeight + gap) * 2};
    game.settingsButton.text = "SETTINGS";
    drawButton(game.settingsButton);

    return;
}

//HELPER - Draw a button
// void drawButton(const char* text, Vector2 position, float width, float height, int fontSize, Color backgroundColor, Color textColor, bool hovered, bool pressed) {
//     //Draw Rectangle 
//     DrawRectangleV(position, {width, height}, backgroundColor);
//     float textWidth = MeasureText(text, fontSize);
//     DrawText(text, position.x + textWidth/2.0f, position.y + fontSize, fontSize, textColor);
//     DrawRectangleLinesEx({position.x, position.y, width, height}, 2.0f, BLACK);
// }

void drawButton(const Button& button) {
    const float hoverScale = 1.08f;
    float scale = button.isHovered ? hoverScale : 1.0f;
    float drawWidth = button.width * scale;
    float drawheight = button.height * scale;
    DrawRectangle(button.position.x + button.outlineOffset, button.position.y + button.outlineOffset, drawWidth, drawheight, button.strokeColor);
    DrawRectangle(button.position.x, button.position.y, drawWidth, drawheight, button.backgroundColor);
    DrawRectangleLinesEx({button.position.x, button.position.y, drawWidth, drawheight}, 8.0f, button.strokeColor);
    float textX = button.position.x + (drawWidth - MeasureText(button.text, button.fontSize))/2;
    float textY = button.position.y + (drawheight - button.fontSize)/2.0f;
    DrawText(button.text, textX, textY, button.fontSize, button.textColor);
}

void updateButton(Button& button) {
    Rectangle bounds = {
        button.position.x,
        button.position.y,
        button.width,
        button.height
    };

    button.isHovered = CheckCollisionPointRec(GetMousePosition(), bounds);
    button.isPressed = (button.isHovered && IsMouseButtonReleased(MOUSE_BUTTON_LEFT));
}