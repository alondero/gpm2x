/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041ec30.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "text.h"
#include "staff.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char mechanic_names;
extern char team_names;
extern char engineer_names;
extern char designer_names;
extern char commercial_manager_names;
extern int panel_y;
extern char text_buffer[];
extern short player_team;
extern int panel_x;
extern char staff_kind;
extern int app_instance;
extern int panel_width;
extern unsigned char * ability_names[];
extern unsigned char * long_rating_bars[];
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int team_with_next_staff(int kind, unsigned int person);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int strcpy();

void draw_recruitment_row(int row, int redraw)
{
    int dead8_7;
    char text[52];
    int this_color;
    int a;
    int this_row;
    int ability;
    int c;
    int this_name;
    int x_p;
    int the_rowtext;

    c = 0x49;
    x_p = 0x99;
    a = 0xe6;
    strcpy(text, (char *)load_text(0x25e4));
    c = c + (row << 4);
    if ((row == -1) && (page_choice_1 == 0)) {
        LoadStringA(app_instance, 0x1942, &text_buffer, 0xff);
        the_rowtext = (int)&text_buffer;
        this_name = &team_names + (unsigned int)teams[player_team].name * 0x14;
        ability = -1;
        if (page_choice_2 == -1) {
            this_color = 0xdc;
        }
        else {
            this_color = 0xb;
        }
    }
    else {
        if (page_choice_1 == 0) {
            dead8_7 = 0xf;
        }
        else {
            row = row + 0x10;
            dead8_7 = 0x20;
        }
        this_row = row;
        if (page_choice_2 + page_choice_1 == this_row) {
            this_color = 0xdc;
        }
        else {
            if (team_with_next_staff((int)staff_kind, this_row) != 0xe) {
                this_color = 100;
            }
            else {
                this_color = 0xb;
            }
        }
        switch(staff_kind) {
        case 4:
            the_rowtext = &designer_names + designers[this_row].id * 0x14;
            this_name = &team_names +
                (unsigned int)teams[designers[this_row].team].name * 0x14;
            ability = (int)designers[this_row].ability;
            if (((unsigned int)teams[designers[this_row].team].control == 2) ||
                (designers[this_row].team == '\r')) {
                this_name = text;
            }
            break;
        case 5:
            the_rowtext = &engineer_names + engineers[this_row].id * 0x14;
            this_name = &team_names +
                (unsigned int)teams[engineers[this_row].team].name * 0x14;
            ability = (int)engineers[this_row].ability;
            if (((unsigned int)teams[engineers[this_row].team].control == 2) ||
                (engineers[this_row].team == '\r')) {
                this_name = text;
            }
            break;
        case 6:
            the_rowtext = &mechanic_names + mechanics[this_row].id * 0x14;
            this_name = &team_names +
                (unsigned int)teams[mechanics[this_row].team].name * 0x14;
            ability = (int)mechanics[this_row].ability;
            if (((unsigned int)teams[mechanics[this_row].team].control == 2) ||
                (mechanics[this_row].team == '\r')) {
                this_name = text;
            }
            break;
        case 7:
            the_rowtext = &commercial_manager_names + commercial_managers[this_row].id * 0x14;
            this_name = &team_names +
                (unsigned int)teams[commercial_managers[this_row].team].name * 0x14;
            ability = (int)commercial_managers[this_row].ability;
            if (((unsigned int)teams[commercial_managers[this_row].team].control == 2) ||
                (commercial_managers[this_row].team == '\r')) {
                this_name = text;
            }
            break;
        }
    }
    draw_panel_text(the_rowtext, 0x14, c, 0, this_color);
    draw_panel_text(this_name, x_p, c, 0, this_color);
    if (ability < 0) {
        draw_panel_text("???", a, c, 0, this_color);
    }
    else if (this_color == 0xdc) {
        draw_panel_text(long_rating_bars[ability], a, c, 0, this_color);
    }
    else {
        draw_panel_text(ability_names[ability], a, c, 0, this_color);
    }
    if (redraw != 0) {
        show_area(panel_x, c + panel_y, panel_width, 0x10);
    }
}
