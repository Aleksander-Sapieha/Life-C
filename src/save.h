#ifndef _SAVE_H
#define _SAVE_H

#include "player.h"

#include <stdlib.h>
#include <stdio.h>

FILE *sav;

void saveGame(Player *player);

bool loadGame(Player *player);

#endif