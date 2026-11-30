#ifndef CAR_H
#define CAR_H

#include "raylib.h"

typedef struct{
    Rectangle rectangle;
    float speed;
    int direction;
} Car;

void createCar(Car *car, float x, float y, float width, float height, float speed, int direction);

void updateCar(Car *car, int screenWidth);

void drawCar(Car *car, Texture carTexture,Rectangle source);

void scrollCar(Car *car, float distance);

void removeOffScreenCars(Car cars[], int *carCount, int screenHeight);

void spawnCar(Car cars[], int *carCount, int maxCars, float y, int screenWidth);
#endif