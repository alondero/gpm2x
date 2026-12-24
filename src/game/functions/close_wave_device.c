/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
#include <windows.h>

extern HWAVEOUT wave_device;

void close_wave_device()
{
    waveOutClose(wave_device);
    return;
}
