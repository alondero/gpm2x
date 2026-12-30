/* Mods: a folder mods\\NAME in the game folder holds files with the names of the game's own ones, such as MAIN3.PCX,
 * DEFAULTS.GCF (the season) or WAL\\FAN1.WAV. While gpm2x.ini names it, the game reads those instead:
 *
 *     [mods]
 *     folders=season97, new pictures
 *
 * The first folder with the file wins. The files of the game stay as they are, and so do saved games, which are opened in
 * another way or by their full name.
 */
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "mods.h"
#include "options.h"

#define MOST_MODS 8

static char folders[MOST_MODS][MAX_PATH];
static int count;

void find_mods(void)
{
    char names[500], base[MAX_PATH], *name, *end;

    count = 0;
    if (option(OPTION_ORIGINAL)) {
        return;
    }
    GetPrivateProfileStringA("mods", "folders", "", names, sizeof(names), settings_file());
    GetCurrentDirectoryA(sizeof(base), base);
    for (name = strtok(names, ","); name != NULL && count < MOST_MODS; name = strtok(NULL, ",")) {
        name += strspn(name, " ");
        for (end = name + strlen(name); end > name && end[-1] == ' '; end--) {
            end[-1] = 0;
        }
        if (name[0] != 0 && strstr(name, "..") == NULL
            && snprintf(folders[count], sizeof(folders[count]), "%s\\mods\\%s", base, name) < (int)sizeof(folders[count])) {
            count++;
        }
    }
}

int mod_count(void)
{
    return count;
}

const char *mod_folder(int index)
{
    return index >= 0 && index < count ? folders[index] : NULL;
}

const char *mod_file(const char *name)
{
    static char found[MAX_PATH * 2];
    int i;

    if (name[0] != 0 && name[0] != '\\' && name[1] != ':') {
        for (i = 0; i < count; i++) {
            snprintf(found, sizeof(found), "%s\\%s", folders[i], name);
            if (GetFileAttributesA(found) != INVALID_FILE_ATTRIBUTES) {
                return found;
            }
        }
    }
    return name;
}

int __stdcall mod_lopen(const char *name, int mode)
{
    return _lopen(mode == OF_READ ? mod_file(name) : name, mode);
}
