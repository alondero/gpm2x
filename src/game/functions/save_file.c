/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00403510.

#define WIN32_LEAN_AND_MEAN
#define _chmod _chmod_hidden
#include <windows.h>
#undef _chmod

int _chmod();

unsigned int save_file(LPCSTR name, LPCCH buffer, UINT size)
{
    HFILE file;

    file = _lcreat(name, 0);
    if (file == -1) {
        if (_chmod(name, 0x180) != 0) {
            MessageBeep(0);
        }
        file = _lcreat(name, 0);
        if (file == -1) {
            return 0;
        }
    }
    _lwrite(file, buffer, size);
    _lclose(file);
    return 1;
}
