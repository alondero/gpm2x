/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ed080.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef sprintf
#undef strchr
#include "text.h"
#include "rules.h"
#include "track.h"

extern unsigned char roll_row;
extern int roll_y;
extern unsigned char text_buffer[];
extern unsigned int app_instance;
extern short current_year;
extern unsigned int active_control;
extern unsigned char * country_names[];
int text_width(int text, unsigned int font);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int restore_screen(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int control_under_mouse(void);
int restore_area(int x, int y, int width, int height);
int sprintf();
int strchr();

void scroll_calendar_roll(void)
{
    int zero_2;
    char this_text[52];
    int f;
    int this_row;
    int g;
    f = roll_y;
    this_row = (unsigned int)roll_row;
    zero_2 = 0;
    restore_screen();
    while ((f < 0x168) && (this_row < (int)(unsigned int)rules.races_in_season)) {
        draw_aligned_text(tracks[rules.season_tracks[this_row]].name, 100, f, 0x19, 0, 0);
        draw_aligned_text(country_names[tracks[rules.season_tracks[this_row]].country], 0x15e,
            f, 0xe0, 0, 0);
        f = f + 0x23;
        this_row = this_row + 1;
    }
    roll_y = roll_y - 4;
    if (roll_y < 0x32) {
        roll_y = roll_y + 0x23;
        roll_row++;
        if (rules.races_in_season == roll_row) {
            roll_y = 0x168;
            roll_row = 0;
        }
    }
    restore_area(0x32, 0x28, 0x244, 0x1e);
    restore_area(0x32, 0x168, 0x244, 0x1a);
    if ((control_under_mouse() == 1) && (active_control == 1)) {
        draw_control(1, 0x40);
    }
    else {
        draw_control(1, 0);
    }
    sprintf(this_text, "%d ", current_year + 1);
    sprintf(strchr(this_text, 0), "%s", load_text(0x22fe));
    g = 0x140 - (text_width((int)this_text, 9) >> 1);
    sprintf(this_text, "%d ", current_year + 1);
    g = draw_aligned_text(this_text, g, 0x24, 0xe0, 0, 0);
    draw_aligned_text(load_text(0x22fe), g, 0x24, 0xb, 0, 0);
    show_area(0x13, 0x14, 0x24e, 0x28);
    show_area(0x32, 0x3c, 0x24e, 300);
}
