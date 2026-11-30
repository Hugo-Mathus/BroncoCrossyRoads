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

void drawTrain(Train *train, Texture trainImage)
{
    (void)trainImage; //here emilio has to 

    DrawRectangleRec(train->rectangle, BROWN);
}

void scrollTrain(Train *train, float distance)
{
    train->rectangle.y += distance;
}