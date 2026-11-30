#include "car.h"

void createCar(Car *car, float x, float y, float width, float height, float speed, int direction){
    car -> rectangle.x = x;
    car -> rectangle.y = y;

    car -> rectangle.width = width;
    car -> rectangle.height = height;

    car -> speed = speed;
    car -> direction = direction;
}

void updateCar(Car *car, int screenWidth)
{
    car->rectangle.x += car->speed * car->direction * GetFrameTime();

    // Moving right
    if (car->direction == 1 &&
        car->rectangle.x > screenWidth)
    {
        car->rectangle.x = -car->rectangle.width;
    }

    // Moving left
    if (car->direction == -1 &&
        car->rectangle.x + car->rectangle.width < 0)
    {
        car->rectangle.x = screenWidth;
    }
}
void drawCar(Car *car, Texture carTexture,Rectangle source)
{
    Rectangle destination = {car->rectangle.x,car->rectangle.y,180,90};
    DrawTexturePro(carTexture,source,destination,(Vector2){0, 0},0.0f,WHITE);
}

void scrollCar(Car *car, float distance)
{
    car->rectangle.y += distance;
}

void removeOffScreenCars(Car cars[], int *carCount,int screenHeight){
    int i = 0;

    while (i < *carCount) {

        if (cars[i].rectangle.y >= screenHeight) {

            cars[i] = cars[*carCount - 1];
            (*carCount)--;

        } else {
            i++;
        }
    }
}

void spawnCar(Car cars[], int *carCount, int maxCars, float y, int screenWidth){
    if (*carCount >= maxCars) {
        return;
    }
    createCar(&cars[*carCount], screenWidth, y, 140, 90, 200.0f, -1);
    (*carCount)++;
}