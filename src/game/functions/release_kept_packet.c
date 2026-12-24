/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00504bb0.

#include "kept_packet.h"
__declspec(dllimport) int __stdcall GlobalFree(int);

int release_kept_packet(int place)
{
    if (kept_packets[place].is_used != 0) {
        GlobalFree(kept_packets[place].memory);
        kept_packets[place].is_used = 0;
        return 1;
    } else {
        return 0;
    }
}
