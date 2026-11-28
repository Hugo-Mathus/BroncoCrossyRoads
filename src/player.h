#ifndef PLAYER_H
#define PLAYER_H
#include <stdbool.h>

typedef struct{
  int x;
  int y;
  bool alive;
} Player;

void createPlayer(Player *player);

int getX(const Player *player);
int getY(const Player *player);

void movePlayer(Player *player);
void drawPlayer(const Player *player);

void killPlayer(Player *player);
bool isPlayerAlive(const Player *player);

#endif