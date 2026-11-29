#include "collisions.h"

#define PLAYER_SIZE 100

Rectangle getPlayerRectangle(const Player *player)
{
    Rectangle rect = {
        getX(player)+30,
        getY(player)+2,
        38,
        96
    };

    return rect;
}



int playerHitsCar(const Player *player, const Car *car)
{
    Rectangle playerRect = getPlayerRectangle(player);

    return CheckCollisionRecs(playerRect, car->rectangle);
}

bool playerHitsAnyCar(const Player *player, const Car cars[], int carCount)
{
    for (int i = 0; i < carCount; i++)
    {
        if (playerHitsCar(player, &cars[i]))
        {
            return true;
        }
    }
    return false;
}

int playerHitsTrain(const Player *player, const Train *train){
    Rectangle playerRect = getPlayerRectangle(player);
    return CheckCollisionRecs(playerRect, train->rectangle);
}

bool playerHitsAnyTrain(const Player *player, const Train trains[], int trainCount){
    for (int i = 0; i < trainCount; i++){
        if (playerHitsTrain(player, &trains[i])){
            return true;
        }
    }
    return false;
}