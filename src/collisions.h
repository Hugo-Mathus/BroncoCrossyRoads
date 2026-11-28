#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "player.h"
#include "tree.h"
#include "car.h"
#include <stdbool.h>

int playerHitsTree(const Player *player, const Tree *tree);
int playerHitsCar(const Player *player, const Car *car);

bool playerHitsAnyTree(const Player *player, const Tree trees[],int treeCount);
bool playerHitsAnyCar(const Player *player, const Car cars[], int carCount);

#endif