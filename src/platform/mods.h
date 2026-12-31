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
/* All folders in mods, for the player to choose from: first those of gpm2x.ini in their order, then the rest. */
#define MOST_MOD_ENTRIES 100

struct mod_entry {
    char name[64];
    int is_active, is_missing; /* missing: gpm2x.ini names a folder that is not there */
    int files;                 /* in the folder and those inside it */
};

struct mod_list {
    int count;
    struct mod_entry entries[MOST_MOD_ENTRIES];
};

void find_mod_list(struct mod_list *list);
const char *mod_list_problem(const struct mod_list *list); /* why it cannot be kept, or NULL */
int save_mod_list(const struct mod_list *list); /* for the next start; 0 when gpm2x.ini cannot be written */

/* What _lopen in the files of the game becomes (compat.h). */
int __stdcall mod_lopen(const char *name, int mode);

#endif
