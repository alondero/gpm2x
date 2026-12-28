/* Saves the game at the start of each race weekend, as the original did only for the host of a network game. The files are
 * SaveGame\\Auto1.gps, the newest, to AutoN.gps, the oldest; the option autosave says how many. The liveries of the
 * player's own that are kept beside a saved game (src/port/livery.c) are moved along with it.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>

#include "../platform/options.h"
#include "autosave.h"

extern char game_folder[];
int save_or_load(int mode, char *name);

static void auto_name(char *name, int number)
{
    snprintf(name, MAX_PATH, "%s\\SaveGame\\Auto%d.gps", game_folder, number);
}

static void livery_name(char *name, int number)
{
    snprintf(name, MAX_PATH, "%s\\SaveGame\\Auto%d.liv", game_folder, number);
}

void autosave(void)
{
    char name[MAX_PATH], next[MAX_PATH], folder[MAX_PATH];
    int number;

    if (option(OPTION_AUTOSAVE) == 0) {
        return;
    }
    snprintf(folder, sizeof(folder), "%s\\SaveGame", game_folder);
    CreateDirectoryA(folder, NULL);
    for (number = option(OPTION_AUTOSAVE) - 1; number > 0; number--) {
        auto_name(name, number);
        auto_name(next, number + 1);
        MoveFileExA(name, next, MOVEFILE_REPLACE_EXISTING);
        livery_name(name, number);
        livery_name(next, number + 1);
        MoveFileExA(name, next, MOVEFILE_REPLACE_EXISTING);
    }
    auto_name(name, 1);
    save_or_load(1, name);
}
