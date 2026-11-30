#ifndef _UTILS_H
#define _UTILS_H

#ifdef _WIN64
#define CLEAR "cls"
#else
#define CLEAR "clear"
#endif // _WIN64

#include <stddef.h>

void getSavePath(char *path, size_t size);

#define SAVE_PATH getSavePath()

void clearScreen(void);

#endif // _UTILS_H