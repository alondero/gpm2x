/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b81e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

void pause_for_sound(void)
{
    unsigned char unread[200];

    Sleep(3);
}
