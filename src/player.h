#ifndef _PLAYER_H
#define _PLAYER_H

// Standard headers
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    char name[100];
    int age;
    int health;
    int happiness;
    int money;
    int social;
    char job[50];
    bool married;
    int children;
    bool ownsHouse;
    bool retired;
} Player;

Player createPlayer(const char *name);

void showStatus(Player *p);

bool isAlive(Player *p);

void clampStats(Player *p);

#endif // _PLAYER_H