#include "train.h"

void createTrain(Train *train, float x, float y, float width, float height, float speed, int direction)
{
    train->rectangle = (Rectangle){x, y, width, height};
    train->speed = speed;
    train->direction = direction;
}

void updateTrain(Train *train, int screenWidth)
{
    train->rectangle.x += train->speed * train->direction * GetFrameTime();

    if (train->direction == 1)
    {
        if (train->rectangle.x >= screenWidth)
        {
            train->rectangle.x = -train->rectangle.width;
        }
    }
    else if (train->direction == -1)
    {
        if (train->rectangle.x + train->rectangle.width <= 0)
        {
            train->rectangle.x = screenWidth;
        }
    }
}

void drawTrain(Train *train, Texture trainImage, Rectangle source){
    float groupSize = train->rectangle.height;

    int groupCount = (int)(train->rectangle.width / groupSize);

    for (int i = 0; i < groupCount; i++) {

        Rectangle destination = {
            train->rectangle.x + i * groupSize,
            train->rectangle.y,
            groupSize,
            groupSize
        };

        DrawTexturePro(
            trainImage,
            source,
            destination,
            (Vector2){0, 0},
            0.0f,
            WHITE
        );
    }
}

void scrollTrain(Train *train, float distance)
{
    train->rectangle.y += distance;
}

void removeOffScreenTrains(Train trains[], int *trainCount, int screenHeight){
    int i = 0;

    while (i < *trainCount) {

        if (trains[i].rectangle.y >= screenHeight) {

            trains[i] = trains[*trainCount - 1];
            (*trainCount)--;

        } else {
            i++;
        }
    }
}

void spawnTrain(Train trains[], int *trainCount, int maxTrains, float y, int screenWidth){
    if (*trainCount >= maxTrains) {
        return;
    }
    createTrain(&trains[*trainCount], screenWidth, y, 400, 100, 350.0f, -1);
    (*trainCount)++;
}