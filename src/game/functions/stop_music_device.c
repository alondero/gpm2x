/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b38f0.

extern unsigned int sound_is_playing;
extern unsigned short music_device;
int __stdcall mciSendCommandA(int, int, int, int);

void stop_music_device(void)
{
    if (music_device != 0) {
        mciSendCommandA((unsigned int)music_device, 0x808, 2, 0);
    }
    sound_is_playing = 0;
}
