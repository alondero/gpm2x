/* Folders of files that take the place of those of the game (mods.c). */
#ifndef GPM2X_MODS_H
#define GPM2X_MODS_H

/* After the game folder was entered. */
void find_mods(void);
/* The mod folders, in the order they are searched. */
int mod_count(void);
const char *mod_folder(int index);
/* The file to open for a name in the game folder: the one of a mod, or the name itself. */
const char *mod_file(const char *name);
/* What _lopen in the files of the game becomes (compat.h). */
int __stdcall mod_lopen(const char *name, int mode);

#endif
