/* See setup_names.h. */
#include <stdio.h>
#include <string.h>

#include "setup_names.h"
#include "team.h"

#define DIALOG_NAME 0x104 /* set_file_filters gives this as the size */

void keep_setup_name(int team, int seat, const char *path)
{
    char *name = teams[team].setup_name[seat];
    const char *file = strrchr(path, '\\');

    if (strlen(path) >= sizeof(teams[0].setup_name[0]) && file != NULL) {
        path = file + 1;
    }
    snprintf(name, sizeof(teams[0].setup_name[0]), "%s", path);
}

void copy_setup_name(int team, int from_seat, int to_seat)
{
    char *to = teams[team].setup_name[to_seat];

    memmove(to, teams[team].setup_name[from_seat], sizeof(teams[0].setup_name[0]));
    to[sizeof(teams[0].setup_name[0]) - 1] = 0;
}

void name_of_test_setup(char *to, int room, int team, int seat)
{
    char path[sizeof(teams[0].setup_name[0])];
    const char *name;
    char *dot;

    snprintf(path, sizeof(path), "%.*s", (int)sizeof(path) - 1, teams[team].setup_name[seat]);
    name = strrchr(path, '\\') != NULL ? strrchr(path, '\\') : strrchr(path, ':');
    snprintf(to, room, "%s", name != NULL ? name + 1 : path);
    dot = strrchr(to, '.');
    if (dot != NULL) {
        *dot = 0;
    }
}

int own_dialog_name(const char *text)
{
    static char name[DIALOG_NAME];

    snprintf(name, sizeof(name), "%s", text);
    return (int)name;
}
