/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00408210.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int buffer_handles[];

void free_buffers(void)
{
    int i;

    for (i = 0; i < 0xe; i = i + 1) {
        if (buffer_handles[i] != 0) {
            GlobalUnlock((HGLOBAL)buffer_handles[i]);
            GlobalFree((HGLOBAL)buffer_handles[i]);
            buffer_handles[i] = 0;
        }
    }
}
