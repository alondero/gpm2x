/* The folder with GPM2.EXE, as main.c finds it. */
#ifndef GPM2X_FOLDER_H
#define GPM2X_FOLDER_H

/* Whether folder holds GPM2.EXE as a file. */
int is_game_folder(const char *folder);

/* Copies into folder the folder that path names: path itself, or the folder that holds GPM2.EXE when path ends in
 * GPM2.EXE. A drive root keeps its separator; other trailing separators are left out. Returns 1 when path is not
 * empty and its name fits, without asking whether the folder or GPM2.EXE exists. */
int named_game_folder(const char *path, char *folder, int size);

/* Copies into folder the game folder that the command line names: the folder itself, or the GPM2.EXE inside it.
 * Returns 1 when it names one, 0 when it does not, so the game still sees the line as the save to load. text may be
 * NULL. */
int game_folder_from_command_line(const char *text, char *folder, int size);

#endif
