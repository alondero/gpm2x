/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043be40.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort
#include "sort.h"
#include "team.h"

extern int page_choice_1;
extern int marked_driver[];
extern int sponsor_order[];
extern int panel_y;
extern char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_width;
extern int panel_flags;
extern short game_difficulty;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int draw_team_selection_panel(void);
int team_selection_panel_action(void);
int add_customise_buttons(unsigned char buttons);
unsigned int compare_unsigned();
int qsort();

struct frame {
    int ff;
    struct sort_entry entries[13];
    unsigned char unused[6];
    int team;
    unsigned char pay_place[8];
};

void show_team_selection_panel(void)
{
    struct frame s;

    s.team = 0;
    s.pay_place[0] = 2;
    s.pay_place[1] = 5;
    s.pay_place[2] = 7;
    s.pay_place[3] = 10;
    s.pay_place[4] = 0xc;
    for (s.team = 0; s.team < 0xd; s.team = s.team + 1) {
        s.entries[s.team].item = (unsigned char)s.team;
        s.entries[s.team].score = (unsigned int)teams[s.team].last_position;
    }
    qsort(s.entries, 0xd, 6, compare_unsigned);
    for (s.team = 0; s.team < 0xd; s.team = s.team + 1) {
        sponsor_order[s.team] = (unsigned int)s.entries[s.team].item;
    }
    page_choice_1 = marked_driver[s.pay_place[game_difficulty]];
    LoadStringA(app_instance, 0x1ac3, &text_buffer, 0xff);
    s.ff = (int)&text_buffer;
    open_panel(s.ff, 0x158, 0x186, 0, draw_team_selection_panel, team_selection_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (s.team = 0; s.team < 0xd; s.team = s.team + 1) {
        add_panel_hotspot(sponsor_order[s.team] + 2, 0x12, s.team * 0x11 + 0x1e, panel_width - 0x24, 0x10
            );
    }
    show_panel(0);
}
