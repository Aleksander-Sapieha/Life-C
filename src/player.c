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
#include <sourceguy/print.h>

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
    println("Life: C Edition v1.0.0");
    lnprintln("--- Status ---");
    println("Name: ", p->name);
    println("Age: ", p->age);
    println("Health: ", p->health);
    println("Happiness: ", p->happiness);
    println("Money: $", p->money);
    println("Social: ", p->social);
    println("Job: ", p->job);
    println("Married: ", p->married ? "Yes" : "No");
    println("Children: ", p->children);
    println("Owns House: ", p->ownsHouse ? "Yes" : "No");
    println("Retired: ", p->retired ? "Yes" : "No");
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

