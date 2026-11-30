#include "animation.h"

void loadAnimation(Animation *animation,
                   const char *filename,
                   int frameWidth,
                   int frameHeight,
                   int frameCount,
                   float fps)
{
    *animation = (Animation){0};

    animation->texture = LoadTexture(filename);

    animation->frameWidth = frameWidth;
    animation->frameHeight = frameHeight;
    animation->frameCount = frameCount;

    animation->currentFrame = 0;

    animation->columns =
        animation->texture.width / frameWidth;

    animation->frameDuration = 1.0f / fps;
    animation->elapsedTime = 0.0f;
}

void updateAnimation(Animation *animation)
{
    animation->elapsedTime += GetFrameTime();

    while (animation->elapsedTime >= animation->frameDuration) {

        animation->elapsedTime -= animation->frameDuration;

        animation->currentFrame++;

        if (animation->currentFrame >= animation->frameCount) {
            animation->currentFrame = 0;
        }
    }
}

Rectangle getAnimationSource(const Animation *animation)
{
    int column = animation->currentFrame % animation->columns;
    int row = animation->currentFrame / animation->columns;

    Rectangle source = {
        column * animation->frameWidth,
        row * animation->frameHeight,
        animation->frameWidth,
        animation->frameHeight
    };

    return source;
}

void unloadAnimation(Animation *animation)
{
    UnloadTexture(animation->texture);
}