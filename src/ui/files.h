/* The player's own files as a list, for screens that show them in place of a dialog of Windows. */
#ifndef GPM2X_UI_FILES_H
#define GPM2X_UI_FILES_H

#define FILE_NAME_ROOM 48

struct file_list {
    int count;
    char names[120][FILE_NAME_ROOM]; /* without the extension, in the order of the alphabet; longer ones are left out */
};

void list_saved_files(const char *extension, struct file_list *list);              /* those in the folder SaveGame */
int saved_file_path(const char *name, const char *extension, char *path, int size); /* 0 when it does not fit */
int is_file_name(const char *name);                                                 /* Windows accepts it */

#endif
