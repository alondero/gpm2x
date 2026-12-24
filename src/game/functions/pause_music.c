/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b3930.

extern unsigned short music_device;
extern char music_is_paused;
int __stdcall mciSendCommandA(int, int, int, int);

void pause_music()
{
    if (music_device != 0) {
        mciSendCommandA(music_device, 0x809, 2, 0);
        music_is_paused = 1;
    }
}
