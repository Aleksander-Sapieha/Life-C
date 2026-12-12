#ifndef _SAVE_H
#define _SAVE_H

// Custom headers
#include "player.h"

// Standard headers
#include <stdio.h>

void saveGame(Player *player);

bool loadGame(Player *player);

#endif