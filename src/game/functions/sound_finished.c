/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b3a50.

#define WIN32_LEAN_AND_MEAN
#define strcmp strcmp_hidden
#include <windows.h>
typedef DWORD MCIERROR;
#undef strcmp

extern int current_music;
extern int sound_is_playing;
extern int effect_repeats;
extern int restart_sound[];
extern int main_window;
extern unsigned char sound_after_speech;
extern unsigned char sound_after_effect;
int play_race_tune(void);
int play_music(int tune);
int play_wave_file(unsigned int unused_flag, LPCSTR name);
MCIERROR play_with_mci(unsigned char flags, unsigned int handle, unsigned int file_name);
int stop_wave(void);
int strcmp();

void sound_finished(void)
{
    char *name;

    if (sound_is_playing != 0) {
    }
    else {
        if (effect_repeats == 1) {
            name = (char *)&sound_after_effect + 0xb;
            play_wave_file(1, name);
        }
        else if (restart_sound[0] == 1) {
            if (strcmp(&sound_after_speech, "none") != 0) {
                if ((current_music == 0x24) || (current_music == 0x25)) {
                    play_music(0x23, 0);
                }
                else if ((current_music >= 0x12) && (current_music <= 0x21)) {
                    play_music(0x22, 0);
                }
                else if (current_music == 0x26) {
                    play_race_tune();
                }
                else if (current_music == 1) {
                    stop_wave();
                }
                else {
                    name = (char *)&sound_after_speech + 0xb;
                    play_music(current_music + 1, 9);
                }
            }
        }
        else {
            stop_wave();
        }
        if (restart_sound[1] == current_music) {
            play_with_mci(0, main_window, &sound_after_speech);
        }
    }
}
