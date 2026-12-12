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
#include <string.h>
#include <sourceguy/print.h>

static bool validPlayer(const Player *player) {
    return memchr(player->name, '\0', sizeof(player->name)) != NULL &&
           memchr(player->job, '\0', sizeof(player->job)) != NULL &&
           player->age >= 0 &&
           player->health >= 0 && player->health <= 100 &&
           player->happiness >= 0 && player->happiness <= 100 &&
           player->social >= 0 && player->social <= 100 &&
           player->children >= 0 &&
           (player->married == false || player->married == true) &&
           (player->ownsHouse == false || player->ownsHouse == true) &&
           (player->retired == false || player->retired == true);
}

void saveGame(Player *player) {
    char directory[1024];
    char path[1100];

    if (player == NULL || !validPlayer(player)) {
        fprintf(stderr, "Save failed: invalid player data\n");
        return;
    }

    getSavePath(directory, sizeof(directory));

    #ifdef _WIN32
        snprintf(path, sizeof(path), "%s\\save.dat", directory);
    #else
        snprintf(path, sizeof(path), "%s/save.dat", directory);
    #endif

    FILE *file = fopen(path, "wb");

    if (file == NULL) {
        errorln("Save failed");
        return;
    }

    int result = fprintf(file,
                         "LIFE-C-SAVE-1\n%s\n%d\n%d\n%d\n%d\n%d\n%s\n%d\n%d\n%d\n%d\n",
                         player->name,
                         player->age,
                         player->health,
                         player->happiness,
                         player->money,
                         player->social,
                         player->job,
                         player->married ? 1 : 0,
                         player->children,
                         player->ownsHouse ? 1 : 0,
                         player->retired ? 1 : 0);

    int closeResult = fclose(file);
    if (result < 0 || closeResult != 0) {
        errorln("Save failed");
    }
}

void deleteSave(void) {
    char directory[1024];
    char path[1100];

    getSavePath(directory, sizeof(directory));

    #ifdef _WIN32
        snprintf(path, sizeof(path), "%s\\save.dat", directory);
    #else
        snprintf(path, sizeof(path), "%s/save.dat", directory);
    #endif

    (void)remove(path);
}

bool loadGame(Player *player) {
    char directory[1024];
    char path[1100];

    if (player == NULL) {
        return false;
    }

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

    char header[32];
    if (fgets(header, sizeof(header), file) == NULL) {
        fclose(file);
        return false;
    }

    if (strcmp(header, "LIFE-C-SAVE-1\n") == 0) {
        Player loaded;
        int married;
        int ownsHouse;
        int retired;
        int fields = fscanf(file,
                            "%99[^\n]\n%d\n%d\n%d\n%d\n%d\n%49[^\n]\n%d\n%d\n%d\n%d\n",
                            loaded.name,
                            &loaded.age,
                            &loaded.health,
                            &loaded.happiness,
                            &loaded.money,
                            &loaded.social,
                            loaded.job,
                            &married,
                            &loaded.children,
                            &ownsHouse,
                            &retired);
        int trailing = fgetc(file);
        fclose(file);

        if (fields != 11 || trailing != EOF ||
            (married != 0 && married != 1) ||
            (ownsHouse != 0 && ownsHouse != 1) ||
            (retired != 0 && retired != 1)) {
            return false;
        }

        loaded.married = married != 0;
        loaded.ownsHouse = ownsHouse != 0;
        loaded.retired = retired != 0;
        if (!validPlayer(&loaded)) {
            return false;
        }

        *player = loaded;
        return true;
    }

    rewind(file);
    Player legacy;
    bool success = fread(&legacy, sizeof(legacy), 1, file) == 1 &&
                   fgetc(file) == EOF;
    fclose(file);

    if (!success || !validPlayer(&legacy)) {
        return false;
    }

    *player = legacy;
    return true;
}