/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004033d0.

#include <windows.h>

extern char media_folder[];

int load_file_or_default(char *name, void *target, int size)
{
    char buf[100];
    int fd;

    fd = _lopen(name, 0);
    if (fd == -1) {
        strcpy(buf, media_folder);
        strcat(buf, name);
        fd = _lopen(buf, 0);
        if (fd == -1) {
            return 0;
        }
    }
    _hread(fd, target, size);
    _lclose(fd);
    return 1;
}
