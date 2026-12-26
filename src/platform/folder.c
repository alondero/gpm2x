/* Where the game's files are, from the command line or the places that main.c tries after it. */
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "folder.h"

/* The length of folder without the separators at its end, which Windows allows. A root keeps its separator. */
static int folder_length(const char *folder)
{
    int length = (int)strlen(folder);

    while (length > 1 && (folder[length - 1] == '\\' || folder[length - 1] == '/')
           && !(length == 3 && folder[1] == ':')) {
        length--;
    }
    return length;
}

int is_game_folder(const char *folder)
{
    char name[MAX_PATH];
    const char *separator;
    DWORD attributes;
    int length = folder_length(folder);
    int written;

    if (length == 0) {
        return 0;
    }
    separator = folder[length - 1] == '\\' || folder[length - 1] == '/' ? "" : "\\";
    written = snprintf(name, sizeof(name), "%.*s%sGPM2.EXE", length, folder, separator);
    if (written <= 0 || written >= (int)sizeof(name)) {
        return 0;
    }
    attributes = GetFileAttributesA(name);
    return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

/* The first word of text, without the quotes around a path that has spaces. */
static int first_word(const char *text, char *word, int size)
{
    const char *at = text;
    int length = 0;

    if (text == NULL) {
        return 0;
    }
    while (*at == ' ' || *at == '\t') {
        at++;
    }
    if (*at == '"') {
        at++;
        while (*at != 0 && *at != '"') {
            if (length + 1 >= size) {
                return 0;
            }
            word[length++] = *at++;
        }
    } else {
        while (*at != 0 && *at != ' ' && *at != '\t') {
            if (length + 1 >= size) {
                return 0;
            }
            word[length++] = *at++;
        }
    }
    word[length] = 0;
    return length != 0;
}

int named_game_folder(const char *path, char *folder, int size)
{
    const char *base;
    char *end, *slash;
    int length;

    if (path == NULL || path[0] == 0) {
        return 0;
    }
    end = strrchr(path, '\\');
    slash = strrchr(path, '/');
    if (slash != NULL && (end == NULL || slash > end)) {
        end = slash;
    }
    base = end == NULL ? path : end + 1;
    if (_stricmp(base, "GPM2.EXE") == 0) {
        /* GPM2.EXE itself names the folder that holds it; the separator belongs to a drive root. */
        if (end == NULL) {
            if (size < 2) {
                return 0;
            }
            memcpy(folder, ".", 2);
            return 1;
        }
        length = (int)(end - path) + 1;
    } else {
        length = (int)strlen(path);
    }
    if (length >= size) {
        return 0;
    }
    memcpy(folder, path, length);
    folder[length] = 0;
    length = folder_length(folder);
    folder[length] = 0;
    return 1;
}

int game_folder_from_command_line(const char *text, char *folder, int size)
{
    char word[MAX_PATH], candidate[MAX_PATH];
    int length;

    if (!first_word(text, word, sizeof(word)) || !named_game_folder(word, candidate, sizeof(candidate))
        || !is_game_folder(candidate)) {
        return 0;
    }
    length = (int)strlen(candidate);
    if (length >= size) {
        return 0;
    }
    memcpy(folder, candidate, length + 1);
    return 1;
}
