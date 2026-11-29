#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "player.h"
#include "tree.h"
#include "car.h"
#include <stdbool.h>
#include "train.h"

int playerHitsTree(const Player *player, const Tree *tree);
int playerHitsCar(const Player *player, const Car *car);
int playerHitsTrain(const Player *player, const Train *train);

bool playerHitsAnyTree(const Player *player, const Tree trees[],int treeCount);
bool playerHitsAnyCar(const Player *player, const Car cars[], int carCount);
bool playerHitsAnyTrain(const Player *player,const Train trains[], int trainCount);




#endif