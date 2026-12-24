/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b3a00.

extern char sound_after_speech[];
extern int effect_repeats;
extern int restart_sound;
int stop_music_device();
int pause_for_sound();
int strcpy();

void stop_all_music()
{
    restart_sound = 0;
    effect_repeats = 0;
    strcpy(sound_after_speech, "none");
    stop_music_device();
    pause_for_sound("terminate_music");
}
