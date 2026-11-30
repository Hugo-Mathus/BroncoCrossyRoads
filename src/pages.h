#ifndef PAGES_H
#define PAGES_H
#include "raylib.h"
#include <stdbool.h>

void drawEndPage(int score, Texture EndTexture);
bool isStartClicked();
bool isYesClicked();
bool isNoClicked();
void drawStartPage(Texture startTexture);

#endif