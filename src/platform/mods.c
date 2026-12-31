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

/* The list for the player ------------------------------------------------------------------------------------------ */

static int count_files(const char *folder, int depth)
{
    char path[MAX_PATH];
    WIN32_FIND_DATAA found;
    HANDLE search;
    int files = 0;

    if (snprintf(path, sizeof(path), "%s\\*", folder) >= (int)sizeof(path)
        || (search = FindFirstFileA(path, &found)) == INVALID_HANDLE_VALUE) {
        return 0;
    }
    do {
        if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) {
            files++;
        } else if (found.cFileName[0] != '.' && depth < 4
                   && snprintf(path, sizeof(path), "%s\\%s", folder, found.cFileName) < (int)sizeof(path)) {
            files += count_files(path, depth + 1);
        }
    } while (FindNextFileA(search, &found));
    FindClose(search);
    return files;
}

static struct mod_entry *add_entry(struct mod_list *list, const char *name)
{
    struct mod_entry *entry;
    char path[MAX_PATH];
    int i;

    if (list->count == MOST_MOD_ENTRIES || strlen(name) >= sizeof(entry->name) || strchr(name, ',') != NULL) {
        return NULL; /* a comma ends a name in gpm2x.ini */
    }
    for (i = 0; i < list->count; i++) {
        if (lstrcmpiA(list->entries[i].name, name) == 0) {
            return NULL;
        }
    }
    entry = &list->entries[list->count++];
    strcpy(entry->name, name);
    snprintf(path, sizeof(path), "mods\\%s", name);
    entry->is_active = 0;
    entry->is_missing = GetFileAttributesA(path) == INVALID_FILE_ATTRIBUTES;
    entry->files = count_files(path, 0);
    return entry;
}

void find_mod_list(struct mod_list *list)
{
    char names[500], *name, *end;
    WIN32_FIND_DATAA found;
    HANDLE search;

    list->count = 0;
    GetPrivateProfileStringA("mods", "folders", "", names, sizeof(names), settings_file());
    for (name = strtok(names, ","); name != NULL; name = strtok(NULL, ",")) {
        struct mod_entry *entry;

        name += strspn(name, " ");
        for (end = name + strlen(name); end > name && end[-1] == ' '; end--) {
            end[-1] = 0;
        }
        if (name[0] != 0 && strstr(name, "..") == NULL && (entry = add_entry(list, name)) != NULL) {
            entry->is_active = 1;
        }
    }
    search = FindFirstFileA("mods\\*", &found);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0 && found.cFileName[0] != '.') {
                add_entry(list, found.cFileName);
            }
        } while (FindNextFileA(search, &found));
        FindClose(search);
    }
}

int save_mod_list(const struct mod_list *list)
{
    char names[500] = "";
    int i, active = 0;

    for (i = 0; i < list->count; i++) {
        size_t length = strlen(names);

        if (!list->entries[i].is_active) {
            continue;
        }
        if (++active > MOST_MODS
            || snprintf(names + length, sizeof(names) - length, "%s%s", length ? "," : "", list->entries[i].name)
                   >= (int)(sizeof(names) - length)) {
            return 0; /* more than the game reads */
        }
    }
    return WritePrivateProfileStringA("mods", "folders", names, settings_file()) != 0;
}
