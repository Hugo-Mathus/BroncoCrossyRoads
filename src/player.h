#include <stdbool.h>
#ifndef PLAYER_H
#define PLAYER_H


typedef struct{
  int x;
  int y;
  bool alive;
  int score;
} Player;

void createPlayer(Player *player);
int getX(const Player *player);
int getY(const Player *player);

// void movePlayer(Player *player);
void movePlayer(Player *player, bool up, bool down, bool left, bool right);
void setHiScore(int score);
int getHiScore();
void drawPlayer(const Player *player);
void killPlayer(Player *player);
bool isPlayerAlive(const Player *player);

#endif