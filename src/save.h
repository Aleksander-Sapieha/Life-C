/*
**  File: Life-C/src/save.h
**  Creator: Aleksander Sapieha (sourceguy68@gmail.com)
**
**  Contributors:
**  Aleksander Sapieha (sourceguy68@gmail.com)
*/

#ifndef _SAVE_H
#define _SAVE_H

// Custom headers
#include "player.h"

// Standard headers
#include <stdio.h>

void saveGame(Player *player);

bool loadGame(Player *player);

void deleteSave(void);

#endif