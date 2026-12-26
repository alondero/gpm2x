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
    int length = folder_length(folder);

    return length != 0 && snprintf(name, sizeof(name), "%.*s\\GPM2.EXE", length, folder) < (int)sizeof(name)
        && GetFileAttributesA(name) != INVALID_FILE_ATTRIBUTES;
}

/* The first word of text, without the quotes around a path that has spaces. */
static int first_word(const char *text, char *word, int size)
{
    const char *at = text;
    int length = 0;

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

int game_folder_from_command_line(const char *text, char *folder, int size)
{
    char word[MAX_PATH];
    char *end, *slash;
    DWORD attributes;
    int length;

    if (!first_word(text, word, sizeof(word))) {
        return 0;
    }
    if (is_game_folder(word)) {
        length = folder_length(word);
        if (length >= size) {
            return 0;
        }
        memcpy(folder, word, length);
        folder[length] = 0;
        return 1;
    }
    attributes = GetFileAttributesA(word);
    if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_DIRECTORY)) {
        return 0;
    }
    /* GPM2.EXE itself names the folder that holds it. */
    end = strrchr(word, '\\');
    slash = strrchr(word, '/');
    if (slash != NULL && (end == NULL || slash > end)) {
        end = slash;
    }
    if (end == NULL) {
        if (_stricmp(word, "GPM2.EXE") != 0 || size < 2) {
            return 0;
        }
        memcpy(folder, ".", 2);
        return is_game_folder(folder);
    }
    if (_stricmp(end + 1, "GPM2.EXE") != 0) {
        return 0;
    }
    length = end == word ? 1 : (int)(end - word);
    if (length >= size) {
        return 0;
    }
    memcpy(folder, word, length);
    folder[length] = 0;
    length = folder_length(folder);
    folder[length] = 0;
    return is_game_folder(folder);
}
