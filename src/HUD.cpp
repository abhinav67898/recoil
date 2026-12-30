#include <raylib.h>
#include "HUD.h"
#include "Arena.h"
#include "Player.h"
#include "Game.h"

void drawHUD(Game& game) {
    switch(game.gameState) {
        case GameState::DEV_DEBUG:
            drawGameOverHUD(game);
            return;
        case GameState::MAIN_MENU:
            drawMainMenuHUD(game);
            return;
        case GameState::GAME_OVER:
            if(game.deathTimer > 1.0f) {
                drawGameOverHUD(game);
            }
            return;
        case GameState::PAUSED:
            drawPausedMenuHUD(game);
            return;
        case GameState::RUNNING:
            drawRunningHUD(game);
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

void drawGameOverHUD(Game& game) {
    DrawRectangle(0, 0, game.WINDOW_WIDTH, game.WINDOW_HEIGHT, Fade(BLACK, 0.6f));
    DrawText("GAME OVER", (GetScreenWidth() - MeasureText("GAME OVER", 100))/2.0f, 140, 100, Color{238, 75, 43, 255});

    float buttonWidth = 400.0f;
    float buttonHeight = 90.0f;
    float gap = 40.0f;
    float buttonPositionX = (GetScreenWidth() - buttonWidth)/2.0f;

    game.restartButton.position = {buttonPositionX, 280};
    game.restartButton.text = "RESTART";
    drawButton(game.restartButton);

    game.mainMenuButton.position = {buttonPositionX, 410};
    game.mainMenuButton.text = "MAIN MENU";
    drawButton(game.mainMenuButton);

    const char* scoreText = TextFormat("Score: %i", game.score);
    DrawText(scoreText, (GetScreenWidth() - MeasureText(scoreText, 24))/2.0f, 240, 24, WHITE);
}

void drawPausedMenuHUD(Game& game) {
    DrawRectangle(0, 0, game.WINDOW_WIDTH, game.WINDOW_HEIGHT, Fade(BLACK, 0.6f));

    float buttonWidth = 400.0f;
    float buttonHeight = 90.0f;
    float gap = 40.0f;
    float buttonPositionX = (GetScreenWidth() - buttonWidth)/2.0f;

    game.resumeButton.position = {buttonPositionX, 165.0f};
    game.resumeButton.text = "RESUME";
    drawButton(game.resumeButton);

    game.restartButton.position = {buttonPositionX, 165.0f + buttonHeight + gap};
    game.restartButton.text = "RESTART";
    drawButton(game.restartButton);

    game.mainMenuButton.position = {buttonPositionX, 165.0f + (buttonHeight + gap) * 2};
    game.mainMenuButton.text = "MAIN MENU";
    drawButton(game.mainMenuButton);
}

void drawRunningHUD(Game& game) {
    const char* scoreText = TextFormat("Score: %i", game.score);
    DrawText(scoreText, 20, 20, 24, WHITE);

    const char* highScoreText = TextFormat("Highest Score: %i", game.highScore);
    DrawText(highScoreText, 20, 52, 24, WHITE);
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
    float drawHeight = button.height * scale;
    float buttonExtraWidth = drawWidth - button.width;
    float buttonExtraHeight = drawHeight - button.height;
    float drawPositionX = button.position.x - buttonExtraWidth/2.0f;
    float drawPositionY = button.position.y - buttonExtraHeight/2.0f;
    DrawRectangle(drawPositionX + button.outlineOffset, drawPositionY + button.outlineOffset, drawWidth, drawHeight, button.strokeColor);
    DrawRectangle(drawPositionX, drawPositionY, drawWidth, drawHeight, button.backgroundColor);
    DrawRectangleLinesEx({drawPositionX, drawPositionY, drawWidth, drawHeight}, 8.0f, button.strokeColor);
    float textX = drawPositionX + (drawWidth - MeasureText(button.text, button.fontSize))/2;
    float textY = drawPositionY + (drawHeight - button.fontSize)/2.0f;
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