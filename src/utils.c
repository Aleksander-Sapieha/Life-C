/*
**  File: Life-C/src/utils.c
**  Creator: Aleksander Sapieha (sourceguy68@gmail.com)
**
**  Contributors:
**  Aleksander Sapieha (sourceguy68@gmail.com)
*/

// Custom headers
#include "utils.h"

// Standard headers
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

#ifdef _WIN32
    #include <direct.h>
    #define MKDIR(path) _mkdir(path)
#else
    #include <sys/stat.h>
    #define MKDIR(path) mkdir(path, 0755)
#endif

void getSavePath(char *path, size_t size) {
    const char *home;

    if (path == NULL || size == 0) {
        return;
    }

    path[0] = '\0';

    #ifdef _WIN32
        home = getenv("LOCALAPPDATA");
        if (home == NULL) home = getenv("USERPROFILE");
        if (home == NULL || home[0] == '\0') home = ".";

        (void)snprintf(path, size, "%s\\LifeSim", home);
    #else
        home = getenv("XDG_DATA_HOME");

        if (home != NULL && home[0] != '\0') {
            (void)snprintf(path, size, "%s/life-c", home);
        } else {
            home = getenv("HOME");
            if (home == NULL || home[0] == '\0') home = ".";

            if (home[0] == '.' && home[1] == '\0') {
                (void)snprintf(path, size, "./.local/share/life-c");
            } else {
                (void)snprintf(path, size, "%s/.local/share/life-c", home);
            }
        }
    #endif

    (void)MKDIR(path);
}

void clearScreen(void) {
    system(CLEAR);
}
