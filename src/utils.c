#include "utils.h"

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

#ifdef _WIN32
#include <direct.h>
#define MKDIR(path) _mkdir(path)
#else
#define MKDIR(path) mkdir(path, 0755)
#endif

void getSavePath(char *path, size_t size) {
    const char *home;

#ifdef _WIN32
    home = getenv("LOCALAPPDATA");
    if (home == NULL) home = getenv("USERPROFILE");

    snprintf(path, size, "%s\\LifeSim", home);
#else
    home = getenv("XDG_DATA_HOME");

    if (home != NULL && home[0] != '\0') {
        snprintf(path, size, "%s/life-c", home);
    } else {
        home = getenv("HOME");
        snprintf(path, size, "%s/.local/share/life-c", home);
    }
#endif

    MKDIR(path);
}

void clearScreen(void) {
    system(CLEAR);
}
