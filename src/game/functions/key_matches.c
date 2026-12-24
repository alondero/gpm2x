/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407560.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

unsigned int key_matches(unsigned int key, unsigned int shortcut)
{
    if ((key & 0x4000) != 0) {
        if ((key & 0xffffbfff) == shortcut) {
            return 1;
        }
        else {
            return 0;
        }
    }
    else {
        if ((int)VkKeyScanA((CHAR)key) == shortcut) {
            return 1;
        }
        else {
            return 0;
        }
    }
}
