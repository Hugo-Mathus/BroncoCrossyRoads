#include "pages.h"
#include "raylib.h"

#define MAP_W GetScreenWidth()
#define MAP_H GetScreenHeight()

#define BILLY_FACE (Color){106, 69, 46, 255}
#define BILLY_HAIR (Color){214, 202, 170, 255}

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

    button.x = MAP_W / 2.0f + 100;
    button.y = MAP_H - 60;
    button.width = 150;
    button.height = 50;

    return button;
}


// Create the play again button
//static Rectangle getPlayAgainButton() {
  //  Rectangle button;

    //button.x = MAP_W / 2.0f - 245;
    //button.y = MAP_H / 2.0f + 120;
    //button.width = 235;
    //button.height = 58;

    //return button;
//}


// Create the exit button
//static Rectangle getExitButton() {
  //  Rectangle button;

    //button.x = MAP_W / 2.0f + 10;
    //button.y = MAP_H / 2.0f + 120;
    //button.width = 235;
    //button.height = 58;

    //return button;
//}


// Draw the start page
void drawStartPage(Texture startTexture) {
    DrawTexture(startTexture, 0, 0, WHITE);
    drawButton(getStartButton(), "START", BILLY_FACE, BILLY_HAIR);

}


// Draw the end page
void drawEndPage(int score, Texture endTexture) {
    DrawTexture(endTexture, 0, 0, WHITE);
    int textPx = MAP_W / 2.0f + 50;
    int textPy = MAP_H / 2.0f;
    DrawText(TextFormat("%d", score), textPx, textPy + 70, 40, WHITE);
    // Draw the buttons
    // drawButton(getPlayAgainButton(), "PLAY AGAIN",
    //          PLAY_COLOR, BLACK);

    //drawButton(getExitButton(), "EXIT",
    //           EXIT_COLOR, TEXT_COLOR);
}


// Check if the start button is clicked
bool isStartClicked() {
    return isButtonClicked(getStartButton());
}


// Check if the play again button is clicked
//bool isPlayAgainClicked() {
//    return isButtonClicked(getPlayAgainButton());
//}


// Check if the exit button is clicked
//bool isExitClicked() {
//    return isButtonClicked(getExitButton());
//}