/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040e0e0.

#include "settings.h"

extern unsigned int panel_control;
int draw_panel_control(int control, unsigned char flags);
int close_panel(unsigned char flags);
int toggle_control(int control, int style);
int enable_race_menus(void);
int show_race_windows(void);

void race_news_options_panel_action(void)
{
    switch (panel_control) {
    case 0:
        close_panel(0);
        enable_race_menus();
        show_race_windows();
        break;
    default:
        toggle_control(panel_control, 2);
        draw_panel_control(panel_control, 0);
        if (((int)(unsigned int)settings.game_options >> (panel_control + 3) & 1) != 0) {
            settings.game_options = ~(1 << (panel_control + 3)) & settings.game_options;
        }
        else {
            settings.game_options = (1 << (panel_control + 3)) | settings.game_options;
        }
        break;
    }
}
