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

int playerHitsCar(const Player *player, const Car *car)
{
    Rectangle playerRect = getPlayerRectangle(player);

    return CheckCollisionRecs(playerRect, car->rectangle);
}