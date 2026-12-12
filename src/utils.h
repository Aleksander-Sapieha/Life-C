/*
**  File: Life-C/src/utils.h
**  Creator: Aleksander Sapieha (sourceguy68@gmail.com)
**
**  Contributors:
**  Aleksander Sapieha (sourceguy68@gmail.com)
*/

#ifndef _UTILS_H
#define _UTILS_H

#ifdef _WIN32
    #define CLEAR "cls"
#else
#define CLEAR "clear"
#endif // _WIN32

// Standard headers
#include <stddef.h>

void getSavePath(char *path, size_t size);

void clearScreen(void);

#endif // _UTILS_H
