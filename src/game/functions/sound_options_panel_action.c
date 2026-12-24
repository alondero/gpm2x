/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040e390.

#include "settings.h"

extern unsigned int current_music;
extern unsigned char sound_is_playing;
extern unsigned char effect_repeats;
extern unsigned char restart_sound;
extern int sound_options_return;
extern unsigned int panel_control;
int draw_panel_control(int control, unsigned char flags);
int close_panel(unsigned char flags);
int toggle_control(int control, int style);
int set_controls_on(int first, int last, int on, int style);
int follow_music_options(void);
int stop_wave(void);
int random_music(void);
int enable_race_menus(void);
int show_race_windows(void);

void sound_options_panel_action(void)
{
    switch(panel_control) {
    case 0:
        current_music = 0;
        if ((settings.game_options & 1) != 0) {
            if (sound_options_return != 0) {
                follow_music_options();
            }
            else {
                random_music();
            }
        }
        else {
            current_music = 0xffffffff;
            (*(unsigned char *)((char *)&sound_is_playing)) = 1;
            (*(unsigned char *)((char *)&effect_repeats)) = 0;
            (*(unsigned char *)((char *)&restart_sound)) = 0;
            stop_wave();
        }
        close_panel(0);
        enable_race_menus();
        show_race_windows();
        break;
    case 1:
        if ((settings.game_options & 1) != 0) {
            settings.game_options = settings.game_options & 0xfffe;
        }
        else {
            settings.game_options = settings.game_options | 1;
        }
        toggle_control(panel_control, 2);
        draw_panel_control(panel_control, 0);
        break;
    case 2:
        if ((settings.game_options & 2) != 0) {
            settings.game_options = settings.game_options & 0xfffd;
        }
        else {
            settings.game_options = settings.game_options | 2;
        }
        set_controls_on(2, 2, (settings.game_options & 2) >> 1, 2);
        draw_panel_control(2, 0);
        break;
    case 3:
        if ((settings.game_options & 0x100) != 0) {
            settings.game_options = settings.game_options & 0xfeff;
        }
        else {
            settings.game_options = settings.game_options | 0x100;
        }
        set_controls_on(3, 3, (settings.game_options & 0x100) >> 8, 2);
        draw_panel_control(3, 0);
        break;
    }
}
