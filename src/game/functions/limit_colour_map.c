/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043bb90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

void limit_colour_map(LPCSTR name)
{
    unsigned char byte_buffer[256];
    HFILE file_handle;
    unsigned int this_loop;

    file_handle = _lopen(name, 0);
    _lread(file_handle, byte_buffer, 0x100);
    _lclose(file_handle);
    for (this_loop = 0; this_loop < 0x100; this_loop = this_loop + 1) {
        if ((byte_buffer[this_loop] < 10) || (0xf5 <= byte_buffer[this_loop])) {
            byte_buffer[this_loop] = 0x12;
        }
    }
    file_handle = _lcreat(name, 0);
    _lwrite(file_handle, (LPCCH)byte_buffer, 0x100);
    _lclose(file_handle);
}
