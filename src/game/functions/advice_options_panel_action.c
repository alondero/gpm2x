/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040e870.

#include "settings.h"

extern unsigned int panel_control;
extern unsigned int advice_seen;
extern unsigned int advice_seen_2;
extern unsigned int advice_seen_3;
extern unsigned int advice_seen_4;
int close_panel(unsigned char flags);
int enable_race_menus(void);
int show_race_windows(void);

void advice_options_panel_action(void)
{
    switch(panel_control) {
    case 0:
        settings.game_options = settings.game_options | 8;
        advice_seen = 0;
        advice_seen_2 = 0;
        advice_seen_3 = 0;
        advice_seen_4 = 0;
        break;
    case 1:
        settings.game_options = settings.game_options & 0xfff7;
        break;
    }
    close_panel(0);
    enable_race_menus();
    show_race_windows();
}
