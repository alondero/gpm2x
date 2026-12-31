/* Names of files that were made for paths of eight letters and an extension. */
#ifndef GPM2X_SETUP_NAMES_H
#define GPM2X_SETUP_NAMES_H

void keep_setup_name(int team, int seat, const char *path); /* the path, or only the file when that is too long */
void copy_setup_name(int team, int from_seat, int to_seat);
void name_of_test_setup(char *to, int room, int team, int seat); /* the file without folder and extension, cut to the room */
int own_dialog_name(const char *text);                      /* the address of a room for a path, with this text in it */

#endif
