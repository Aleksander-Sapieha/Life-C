/*
**  File: Life-C/src/player.c
**
**  Creator: Aleksander Sapieha (sourceguy68@gmail.com)
**
**  Contributors:
**  Aleksander Sapieha (sourceguy68@gmail.com)
*/

// Custom headers
#include "player.h"

// Standard headers
#include <stdio.h>
#include <string.h>

Player createPlayer(const char *name) {
    Player p;

    snprintf(p.name, sizeof(p.name), "%s", name);
    p.age = 18;
    p.health = 100;
    p.happiness = 50;
    p.money = 100;
    p.social = 50;
    strcpy(p.job, "Unemployed");
    p.married = false;
    p.children = 0;
    p.ownsHouse = false;
    p.retired = false;

    return p;
}

void showStatus(Player *p) {
    printf("Life: C Edition v1.0.0");
    printf("\n--- Status ---\n");
    printf("Name: %s\n", p->name);
    printf("Age: %d\n", p->age);
    printf("Health: %d\n", p->health);
    printf("Happiness: %d\n", p->happiness);
    printf("Money: $%d\n", p->money);
    printf("Social: %d\n", p->social);
    printf("Job: %s\n", p->job);
    printf("Married: %s\n", p->married ? "Yes" : "No");
    printf("Children: %d\n", p->children);
    printf("Owns House: %s\n", p->ownsHouse ? "Yes" : "No");
    printf("Retired: %s\n", p->retired ? "Yes" : "No");
}

bool isAlive(Player *p) {
    return p->health > 0 && p->happiness > 0;
}

void clampStats(Player *p) {
    if (p->health > 100) p->health = 100;
    if (p->happiness > 100) p->happiness = 100;
    if (p->social > 100) p->social = 100;

    if (p->health < 0) p->health = 0;
    if (p->happiness < 0) p->happiness = 0;
    if (p->social < 0) p->social = 0;
}

