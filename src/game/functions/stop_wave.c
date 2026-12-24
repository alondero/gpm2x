/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b38b0.

extern unsigned short music_device;
int stop_music_device(void);
int __stdcall mciSendCommandA(int, int, int, int);

void stop_wave(void)
{
    stop_music_device();
    if (music_device != 0) {
        mciSendCommandA((unsigned int)music_device, 0x804, 2, 0);
        music_device = 0;
    }
}
