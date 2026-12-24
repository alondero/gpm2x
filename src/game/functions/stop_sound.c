/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
#include <windows.h>

void stop_sound()
{
    sndPlaySoundA(0, 3);
    return;
}
