#ifndef ANIMATION_H
#define ANIMATION_H

#include "raylib.h"

typedef struct {
    Texture2D texture;

    int frameWidth;
    int frameHeight;
    int frameCount;
    int currentFrame;
    int columns;

    float frameDuration;
    float elapsedTime;

} Animation;

void loadAnimation(Animation *animation, const char *filename, int frameWidth, int frameHeight, int frameCount, float fps);

void updateAnimation(Animation *animation);

Rectangle getAnimationSource(const Animation *animation);

void unloadAnimation(Animation *animation);

#endif