#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "player.h"
#include "car.h"
#include <stdbool.h>
#include "train.h"

Rectangle getPlayerRectangle(const Player *player);

int playerHitsCar(const Player *player, const Car *car);
int playerHitsTrain(const Player *player, const Train *train);


bool playerHitsAnyCar(const Player *player, const Car cars[], int carCount);
bool playerHitsAnyTrain(const Player *player,const Train trains[], int trainCount);




#endif