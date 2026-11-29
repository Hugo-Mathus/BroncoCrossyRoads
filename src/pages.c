#include "pages.h"
#include "raylib.h"

#define MAP_W GetScreenWidth()
#define MAP_H GetScreenHeight()

// Custom colors
#define BG_COLOR (Color){25, 40, 33, 255}
#define PANEL_COLOR (Color){16, 28, 23, 255}
#define BORDER_COLOR (Color){76, 105, 80, 255}
#define TITLE_COLOR (Color){255, 116, 99, 255}
#define SCORE_COLOR (Color){255, 219, 101, 255}
#define PLAY_COLOR (Color){128, 189, 83, 255}
#define EXIT_COLOR (Color){39, 53, 45, 255}
#define TEXT_COLOR (Color){226, 233, 216, 255}


// Helper function to center text horizontally
static void drawCenteredText(const char *text, int y,
                             int fontSize, Color color) {

    int x = (MAP_W - MeasureText(text, fontSize)) / 2;

    DrawText(text, x, y, fontSize, color);
}


// Helper function to draw a button
static void drawButton(Rectangle button, const char *text,
                       Color buttonColor, Color textColor) {

    // Change color when mouse hovers over the button
    if (CheckCollisionPointRec(GetMousePosition(), button)) {
        buttonColor = ColorBrightness(buttonColor, 0.2f);
    }

    DrawRectangleRounded(button, 0.15f, 8, buttonColor);

    // Center the text inside the button
    int textX = button.x +
                (button.width - MeasureText(text, 25)) / 2;

    int textY = button.y + (button.height - 25) / 2;

    DrawText(text, textX, textY, 25, textColor);
}


// Helper function to check button clicks
static bool isButtonClicked(Rectangle button) {

    return CheckCollisionPointRec(GetMousePosition(), button)
           && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}


// Create the start button
static Rectangle getStartButton() {
    Rectangle button;

    button.x = MAP_W / 2.0f - 100;
    button.y = MAP_H / 2.0f + 50;
    button.width = 200;
    button.height = 60;

    return button;
}


// Create the play again button
static Rectangle getPlayAgainButton() {
    Rectangle button;

    button.x = MAP_W / 2.0f - 245;
    button.y = MAP_H / 2.0f + 120;
    button.width = 235;
    button.height = 58;

    return button;
}


// Create the exit button
static Rectangle getExitButton() {
    Rectangle button;

    button.x = MAP_W / 2.0f + 10;
    button.y = MAP_H / 2.0f + 120;
    button.width = 235;
    button.height = 58;

    return button;
}


// Draw the start page
void drawStartPage() {

    ClearBackground(BG_COLOR);

    drawCenteredText("CROSSY ROAD", 150, 65, TEXT_COLOR);

    drawCenteredText("Help Billy cross the road!",
                     240, 25, TEXT_COLOR);

    drawButton(getStartButton(), "START",
               PLAY_COLOR, BLACK);
}


// Draw the end page
void drawEndPage(int score) {

    ClearBackground(BG_COLOR);

    // Draw decorative tiles
    for (int i = 0; i < MAP_W; i += 100) {

        Color tileColor;

        if ((i / 100) % 2 == 0) {
            tileColor = (Color){45, 68, 48, 255};
        }
        else {
            tileColor = (Color){38, 60, 43, 255};
        }

        DrawRectangle(i, 0, 100, 75, tileColor);
        DrawRectangle(i, MAP_H - 75, 100, 75, tileColor);
    }

    // Create the main panel
    Rectangle panel;

    panel.x = MAP_W / 2.0f - 295;
    panel.y = MAP_H / 2.0f - 215;
    panel.width = 590;
    panel.height = 430;

    // Draw the panel border
    DrawRectangleRounded(panel, 0.05f, 8, BORDER_COLOR);

    // Create the inner panel
    Rectangle innerPanel;

    innerPanel.x = panel.x + 3;
    innerPanel.y = panel.y + 3;
    innerPanel.width = panel.width - 6;
    innerPanel.height = panel.height - 6;

    DrawRectangleRounded(innerPanel, 0.05f, 8, PANEL_COLOR);

    // Draw the text
    drawCenteredText("CROSSY ROAD", 115, 20, TEXT_COLOR);

    drawCenteredText("GAME OVER", 150, 72, TITLE_COLOR);

    drawCenteredText("Better luck next time, Billy!",
                     235, 22, TEXT_COLOR);

    drawCenteredText("FINAL SCORE", 290, 22, TEXT_COLOR);

    drawCenteredText(TextFormat("%02d", score),
                     320, 55, SCORE_COLOR);

    // Draw the buttons
    drawButton(getPlayAgainButton(), "PLAY AGAIN",
               PLAY_COLOR, BLACK);

    drawButton(getExitButton(), "EXIT",
               EXIT_COLOR, TEXT_COLOR);
}


// Check if the start button is clicked
bool isStartClicked() {
    return isButtonClicked(getStartButton());
}


// Check if the play again button is clicked
bool isPlayAgainClicked() {
    return isButtonClicked(getPlayAgainButton());
}


// Check if the exit button is clicked
bool isExitClicked() {
    return isButtonClicked(getExitButton());
}