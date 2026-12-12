/*
**  File: Life-C/src/save.c
**  Creator: Aleksander Sapieha (sourceguy68@gmail.com)
**
**  Contributors:
**  Aleksander Sapieha (sourceguy68@gmail.com)
*/

// Custom headers
#include "player.h"
#include "utils.h"
#include "save.h"

// Standard headers
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>

void saveGame(Player *player) {
    char directory[1024];
    char path[1100];

    getSavePath(directory, sizeof(directory));

    #ifdef _WIN32
        snprintf(path, sizeof(path), "%s\\save.dat", directory);
    #else
        snprintf(path, sizeof(path), "%s/save.dat", directory);
    #endif

    FILE *file = fopen(path, "wb");

    if (file == NULL) {
        perror("Save failed");
        return;
    }

    fwrite(player, sizeof(Player), 1, file);
    fclose(file);
}

bool loadGame(Player *player) {
    char directory[1024];
    char path[1100];

    getSavePath(directory, sizeof(directory));

    #ifdef _WIN32
        snprintf(path, sizeof(path), "%s\\save.dat", directory);
    #else
        snprintf(path, sizeof(path), "%s/save.dat", directory);
    #endif

    FILE *file = fopen(path, "rb");

    if (file == NULL) {
        return false;
    }

    bool success = fread(player, sizeof(Player), 1, file) == 1;

    fclose(file);

    return success;
}