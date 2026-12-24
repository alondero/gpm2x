/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040e580.

#include "text.h"
#include "settings.h"

extern char draw_advice_options_panel[];
extern char advice_options_panel_action[];
extern char text_buffer[];
extern int app_instance;
extern int advice_seen;
extern int advice_seen_2;
extern int advice_seen_3;
extern int advice_seen_4;
extern int open_panel();
extern int add_panel_control();
extern int show_panel();
extern int disable_race_menus();
extern int hide_race_windows();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void show_advice_options_panel(void)
{

    if ((settings.game_options & 8) != 0) {
        settings.game_options = settings.game_options & 0xfff7;
    }
    else {
        settings.game_options = settings.game_options | 8;
        advice_seen = 0;
        advice_seen_2 = 0;
        advice_seen_3 = 0;
        advice_seen_4 = 0;
    }
    return;
    disable_race_menus();
    hide_race_windows();
    open_panel(load_text(0x12c0), 0x184, 0x164, 0, (int)draw_advice_options_panel, (int)advice_options_panel_action);
    add_panel_control(0, load_text(0x12c1), 0xbe, 0x12c, 2, 0x79, 1, 0, 0);
    add_panel_control(0, load_text(0x12c2), 0x118, 0x12c, 2, 0x6e, 1, 0, 0);
    show_panel(0);
}
