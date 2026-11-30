#include "pages.h"
#include "raylib.h"
#include "player.h"
#define MAP_W GetScreenWidth()
#define MAP_H GetScreenHeight()

#define BILLY_FACE (Color){106, 69, 46, 255}
#define BILLY_HAIR (Color){214, 202, 170, 255}
#define SCORE_COLOR (Color){217, 187, 55, 255}



// Helper function to check button clicks
static bool isButtonClicked(Rectangle button) {

    return CheckCollisionPointRec(GetMousePosition(), button)
           && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
static Rectangle getHolderArea(int x, int y, int w, int h) {
    Rectangle area;
    
    area.x = x;
    area.y = y;
    area.width = w;
    area.height = h;
    return area;
}


// Create the start button
static Rectangle getStartButton() {
    const int X = 385;
    const int Y = 450;
    const int W = 200;
    const int H = 85;
    return getHolderArea(X, Y, W, H);
}
//score holders
static Rectangle getScoreArea(int X, int Y, int W, int H) {
    return getHolderArea(X, Y, W, H);
}



// Create the exit button
static Rectangle getNoButton() {
    const int X = 640;
    const int Y = 440;
    const int W = 100;
    const int H = 55;
    return getHolderArea(X, Y, W, H);
}
static Rectangle getYesButton() {
    const int X = 495;
    const int Y = 440;
    const int W = 100;
    const int H = 55;
    return getHolderArea(X, Y, W, H);
}



// Draw the start page
void drawStartPage(Texture startTexture) {
    DrawTexture(startTexture, 0, 0, WHITE);
    Rectangle button = getStartButton();
    //make a hover effect
    if (CheckCollisionPointRec(GetMousePosition(), button)) {
        DrawRectangleRec(button, (Color){255, 255, 255, 40});
    }

}


// Draw the end page
void drawEndPage(int score, Texture endTexture) {
    DrawTexture(endTexture, 0, 0, WHITE);
    const int urX = 445;
    const int urY = 380;
    const int hiX = 445;
    const int hiY = 306;

    const int W = 160;
    const int H = 40;
    Rectangle areaUr = getScoreArea(urX, urY, W, H); //get the score holder for ur_score
    Rectangle areaHi = getScoreArea(hiX, hiY, W, H); //get the score holder for hi_score
    Rectangle yes = getYesButton();
    Rectangle no = getNoButton();
    if (CheckCollisionPointRec(GetMousePosition(), yes)) {
        DrawRectangleRec(yes, (Color){255, 255, 255, 40});
    }
    if (CheckCollisionPointRec(GetMousePosition(), no)) {
        DrawRectangleRec(no, (Color){255, 255, 255, 40});
    }
    int fontSize = 38;
    const char *ur_score = TextFormat("%d", score);
    const char *hi_score = TextFormat("%d", getHiScore());
    int urtextX = areaUr.x + (areaUr.width - MeasureText(ur_score, fontSize))/2;
    int urtextY = areaUr.y + (areaUr.height - fontSize)/2;
    int hitextX = areaHi.x + (areaHi.width - MeasureText(hi_score, fontSize))/2;
    int hitextY = areaHi.y + (areaHi.height - fontSize)/2;
    DrawText(ur_score, urtextX, urtextY, fontSize, SCORE_COLOR);
    DrawText(hi_score, hitextX, hitextY, fontSize, SCORE_COLOR);
}


// Check if the start button is clicked
bool isStartClicked() {
    return isButtonClicked(getStartButton());
}
bool isNoClicked() {
    return isButtonClicked(getNoButton());
}
bool isYesClicked() {
    return isButtonClicked(getYesButton());
}


// Check if the play again button is clicked
//bool isPlayAgainClicked() {
//    return isButtonClicked(getPlayAgainButton());
//}


// Check if the exit button is clicked
//bool isExitClicked() {
//    return isButtonClicked(getExitButton());
//}