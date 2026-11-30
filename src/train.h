#ifndef TRAIN_H
#define TRAIN_H

#include "raylib.h"

typedef struct
{
    Rectangle rectangle;
    float speed;
    int direction;
} Train;

void createTrain(Train *train, float x, float y, float width, float height, float speed, int direction);

void updateTrain(Train *train, int screenWidth);
void drawTrain(Train *train, Texture trainImage, Rectangle source);
void scrollTrain(Train *train, float distance);

void removeOffScreenTrains(Train trains[], int *trainCount, int screenHeight);

void spawnTrain(Train trains[], int *trainCount, int maxTrains, float y, int screenWidth);
#endif