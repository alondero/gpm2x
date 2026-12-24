/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00452f10.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "team.h"
#include "text.h"

extern int unused_0;
extern int unused_1;
extern short player_team;
extern unsigned int panel_y;
extern char text_colour;
extern unsigned char text_buffer[];
extern unsigned int app_instance;
extern unsigned char engine_names;
extern unsigned char team_names;
extern unsigned int panel_x;
extern unsigned int page_subject;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sprintf();
int strcpy();

void draw_engine_row(unsigned int engine, int redraw)
{
    int engine_team;
    int this_team;
    char this_text[200];
    int the_row_y;

    the_row_y = engine * 0x12 + 0x32;
    if (redraw != 0) {
        shade_area(panel_x + 0x14, the_row_y + panel_y, 100, 0x10, 0x700);
    }
    if (engine == page_subject) {
        text_colour = -0x24;
    }
    else {
        text_colour = 11;
    }
    engine_team = -1;
    draw_panel_text(&engine_names + engine * 0x14, 0x14, engine * 0x12 + 0x32, 0, text_colour);
    if (teams[player_team].engine == engine) {
        engine_team = (int)player_team;
    }
    else {
        for (this_team = 0; this_team < 0xd; this_team = this_team + 1) {
            if ((teams[this_team].engine == engine) &&
                (teams[this_team].control != 2)) {
                engine_team = this_team;
                break;
            }
        }
    }
    if (engine_team == -1) {
        draw_panel_text("-------", 0x87, engine * 0x12 + 0x32, 0, text_colour);
    }
    else {
        draw_panel_text(&team_names + (unsigned int)teams[engine_team].name * 0x14, 0x87,
            engine * 0x12 + 0x32, 0, text_colour);
    }
    if (engine_team == -1) {
        strcpy(this_text, "------");
    }
    else {
        if (teams[engine_team].control != 2) {
            sprintf(this_text, load_text(0x17a4), teams[engine_team].position + 1);
        }
        else {
            strcpy(this_text, load_text(0x17a5));
        }
    }
    draw_panel_text(this_text, 0xf5, engine * 0x12 + 0x32, 0, text_colour);
    if (redraw != 0) {
        show_area(panel_x + 0x14, the_row_y + panel_y, 0x11d, 0x10);
    }
}
