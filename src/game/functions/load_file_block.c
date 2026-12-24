/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00403460.

#include <windows.h>

extern char media_folder[];

int load_file_block(char *name, void *buffer, int size, char block)
{
    char buf[200];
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
    _llseek(fd, block * size, 0);
    _lread(fd, buffer, size);
    _lclose(fd);
    return 1;
}
