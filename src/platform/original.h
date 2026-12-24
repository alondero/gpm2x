/* The player's own copy of the original program, the only source of its texts, dialogs, icons and pictures. */
#ifndef GPM2X_ORIGINAL_H
#define GPM2X_ORIGINAL_H

#include <windows.h>

/* Open GPM2.EXE in the current folder. On failure, returns 0 and points *problem at a sentence for the player. */
int open_original(const char **problem);

/* Copy bytes that lie at a virtual address of the original program. Returns 0 if the file does not hold them. */
int read_original(DWORD address, void *target, DWORD size);

#endif
