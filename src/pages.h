#ifndef PAGES_H
#define PAGES_H
#include "raylib.h"
#include <stdbool.h>

void drawEndPage(int score, Texture EndTexture);
bool isStartClicked();
bool isPlayAgainClicked();
bool isExitClicked();
void drawStartPage(Texture startTexture);

#endif