/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b2dc0.

#include <windows.h>

void play_system_sound(char *sound)
{
    sndPlaySoundA(sound, 3);
}
