/* The folder with GPM2.EXE, as main.c finds it. */
#ifndef GPM2X_FOLDER_H
#define GPM2X_FOLDER_H

/* Whether folder holds GPM2.EXE. */
int is_game_folder(const char *folder);

/* Copies into folder the game folder that the command line names: the folder itself, or the GPM2.EXE inside it.
 * Returns 1 when it names one, 0 when it does not, so the game still sees the line as the save to load. */
int game_folder_from_command_line(const char *text, char *folder, int size);

#endif
