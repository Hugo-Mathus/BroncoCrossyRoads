#include "collisions.h"

#define PLAYER_SIZE 32

static Rectangle getPlayerRectangle(const Player *player)
{
    Rectangle rect = {
        getX(player),
        getY(player),
        PLAYER_SIZE,
        PLAYER_SIZE
    };

    return rect;
}

int playerHitsTree(const Player *player, const Tree *tree)
{
    Rectangle playerRect = getPlayerRectangle(player);

    return CheckCollisionRecs(playerRect, tree->rectangle);
}

bool playerHitsAnyTree(const Player *player, const Tree trees[],int treeCount)
{
   for(int i = 0; i< treeCount; i++){
    if(playerHitsTree(player,&trees[i])){
        return true;
    }
   }
   return false;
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