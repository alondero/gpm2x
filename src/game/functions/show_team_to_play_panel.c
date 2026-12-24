/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00448630.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern int team_to_play_kind;
extern char text_buffer[];
extern char ui_mode;
extern int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int show_panel(unsigned char flags);
int close_panel(unsigned char flags);
int draw_team_to_play_panel(void);
int team_to_play_panel_action(void);
int add_customise_buttons(unsigned char buttons);

void show_team_to_play_panel(unsigned int kind)
{

    if (ui_mode == '\n') {
        close_panel(4);
    }
    open_panel(load_text(0x127d), 0x140, 0x8c, 0, draw_team_to_play_panel, team_to_play_panel_action);
    add_customise_buttons(1);
    show_panel(0);
    MessageBeep(0x10);
    team_to_play_kind = kind;
}
