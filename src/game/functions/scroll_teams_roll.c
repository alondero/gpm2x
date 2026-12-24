/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ecb70.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern unsigned char rolled_teams[];
extern unsigned char roll_row;
extern int roll_y;
extern int teams_by_points[];
extern unsigned int page_choice_1;
extern unsigned char team_names;
extern unsigned char season_number;
extern unsigned char text_buffer[];
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern short current_year;
extern unsigned int active_control;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int points_in_season(int team, int season);
int restore_screen(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int control_under_mouse(void);
int restore_area(int x, int y, int width, int height);
int sprintf();

void scroll_teams_roll(void)
{
    int unused;
    int this_xwidth;
    char this_text[52];
    int the_ypos;
    int this_index;

    the_ypos = roll_y;
    this_index = (unsigned int)roll_row;
    unused = 0;
    restore_screen();
    while ((the_ypos < 0x168) && ((int)this_index < ((int)page_choice_1))) {
        if ((unsigned int)*(unsigned char *)(teams_by_points[this_index] + 0xb) == 2) {
            this_text[0] = 0;
        }
        else {
            sprintf(this_text, "%d",
                *(short *)(teams_by_points[this_index] + 0x8b2 + (unsigned int)season_number * 0x1c) + 1);
        }
        draw_aligned_text(this_text, 0x34, the_ypos + 5, 10, 0, 0);
        draw_aligned_text(this_text, 0x32, the_ypos + 3, 0xdc, 0, 0);
        draw_picture((unsigned int)*(unsigned char *)(teams_by_points[this_index] + 3), 0x64, the_ypos, 0x80, 0x1e,
            graphics_buffer);
        the_ypos = the_ypos + 3;
        draw_aligned_text(&team_names + (unsigned int)*(unsigned char *)teams_by_points[this_index] * 0x14, 0xf2,
            the_ypos + 2, 10, 0, 0);
        if ((unsigned int)*(unsigned char *)(teams_by_points[this_index] + 0xb) == 1) {
            draw_aligned_text(&team_names + (unsigned int)*(unsigned char *)teams_by_points[this_index] * 0x14, 0xf0, the_ypos,
                0xe0, 0, 0);
        }
        else {
            draw_aligned_text(&team_names + (unsigned int)*(unsigned char *)teams_by_points[this_index] * 0x14, 0xf0, the_ypos,
                0xdc, 0, 0);
        }
        if ((unsigned int)*(unsigned char *)(teams_by_points[this_index] + 0xb) == 2) {
            this_text[0] = 0;
        }
        else {
            sprintf(this_text, "%d",
                points_in_season((unsigned int)rolled_teams[this_index], (unsigned int)season_number));
        }
        draw_aligned_text(this_text, 0x21e, the_ypos + 2, 10, 0, 0);
        draw_aligned_text(this_text, 0x21c, the_ypos, 0xdc, 0, 0);
        the_ypos = the_ypos + 0x20;
        this_index = this_index + 1;
    }
LAB_004ecdd8:
    roll_y = roll_y - 4;
    if (roll_y < 0x28) {
        roll_y = roll_y + 0x23;
        roll_row++;
        if ((unsigned int)roll_row == page_choice_1) {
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
    this_xwidth = 0x16;
    draw_aligned_text(load_text(0x22fd), this_xwidth, 0x1b, 10, 0, 0);
    this_xwidth = draw_aligned_text(load_text(0x22fd), this_xwidth - 3, 0x18, 0xdc, 0, 0);
    sprintf(this_text, "%d", (int)current_year);
    draw_aligned_text(this_text, this_xwidth + 9, 0x1b, 10, 0, 0);
    draw_aligned_text(this_text, this_xwidth + 6, 0x18, 0xe0, 0, 0);
    show_area(0x13, 0x14, 0x24e, 0x1e);
    show_area(0x32, 0x3c, 0x24e, 300);
}
