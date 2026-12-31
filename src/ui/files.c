/* See files.h. */
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "files.h"

extern char game_folder[];

/* Not with qsort: src/platform/runtime.c has the one of 1994, and with the declaration of <stdlib.h> the program does not
 * link with Visual C++. */
static void sort_names(struct file_list *list)
{
    char next[FILE_NAME_ROOM];
    int i, k;

    for (i = 1; i < list->count; i++) {
        memcpy(next, list->names[i], sizeof(next));
        for (k = i; k > 0 && _stricmp(list->names[k - 1], next) > 0; k--) {
            memcpy(list->names[k], list->names[k - 1], sizeof(next));
        }
        memcpy(list->names[k], next, sizeof(next));
    }
}

int saved_file_path(const char *name, const char *extension, char *path, int size)
{
    int length = snprintf(path, size, "%s\\SaveGame\\%s.%s", game_folder, name, extension);

    return length > 0 && length < size;
}

void list_saved_files(const char *extension, struct file_list *list)
{
    char path[MAX_PATH];
    WIN32_FIND_DATAA found;
    HANDLE search;

    list->count = 0;
    if (!saved_file_path("*", extension, path, sizeof(path))
        || (search = FindFirstFileA(path, &found)) == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        int length = (int)strlen(found.cFileName) - (int)strlen(extension) - 1;

        if (length > 0 && length < FILE_NAME_ROOM && list->count < (int)(sizeof(list->names) / sizeof(list->names[0]))) {
            snprintf(list->names[list->count++], FILE_NAME_ROOM, "%.*s", length, found.cFileName);
        }
    } while (FindNextFileA(search, &found));
    FindClose(search);
    sort_names(list);
}

int is_file_name(const char *name)
{
    return name[0] != 0 && name[0] != ' ' && name[0] != '.' && strpbrk(name, "\\/:*?\"<>|") == NULL;
}
