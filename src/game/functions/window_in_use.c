/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f5810.

#include "window.h"

unsigned int window_in_use(int window)
{
    if ((((window >= 0) && (window < 7)) && (windows[window].handle != 0))
        && (windows[window].in_use != 0)) {
        return 1;
        goto end;
    }
    return 0;
end: ;
}
