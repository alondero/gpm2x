/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b2d90.

extern int main_window;
extern int wave_format;
extern int wave_device;
int __stdcall waveOutOpen(int, int, int, int, int, int);

void open_wave_device()
{
    waveOutOpen(&wave_device, 0, &wave_format, main_window, 0, 0x10000);
    return;
}
