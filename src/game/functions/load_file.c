/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00403340.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
#undef strcpy

extern unsigned char media_folder;
int strcat();
int strcpy();

unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size)
{
    char the_name [100];
    HFILE file;

    file = _lopen(name, 0);
    if (file == -1) {
        strcpy(the_name, &media_folder);
        strcat(the_name, name);
        file = _lopen(the_name, 0);
        if (file == -1) {
            return 0;
        }
    }
    _lread(file, buffer, size);
    _lclose(file);
    return 1;
}
