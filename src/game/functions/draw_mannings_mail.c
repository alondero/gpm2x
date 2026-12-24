/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004da3c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "mail.h"
#include "team.h"

extern int page_choice_3;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern unsigned char * manager_names[];
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
char * trim_name(char *name, char *trimmed);
unsigned char * money_text(unsigned int amount);
int sprintf();

void draw_mannings_mail(int team)
{
    int row_l;
    unsigned char trimmed[32];
    int line_2;
    unsigned int i;
    char the_text[252];
    int the_base;

    i = 0x78;
    line_2 = 0x7c;
    sprintf(the_text, load_text(0xc09));
    draw_text(the_text, 0x78, 0x57, 0);
    sprintf(the_text, load_text(0xfe8), trim_name(manager_names[teams[team].manager],
        trimmed));
    draw_text(the_text, 0x78, line_2, 0);
    line_2 = line_2 + 0x10;
    if (mail[team][page_choice_3].values[1] == 0) {
        draw_text(load_text(0xc08), 0x78, 100, 0);
        line_2 = line_2 + 0x10;
        draw_text(load_text(0xc0a), 0x78, line_2, 0);
        sprintf(the_text, load_text(0xc0b), driver_name(mail[team][page_choice_3].values[0]));
        line_2 = line_2 + 0x10;
        draw_text(the_text, 0x78, line_2, 0);
        line_2 = line_2 + 0x10;
        draw_text(load_text(0xc0d), 0x78, line_2, 0);
        line_2 = line_2 + 0x10;
        draw_text(load_text(0xc0e), 0x78, line_2, 0);
        line_2 = line_2 + 0x10;
        draw_text(load_text(0xc14), 0x78, line_2, 0);
    }
    else if (mail[team][page_choice_3].values[0] == 0x14) {
        draw_text(load_text(0x2292), 0x78, 100, 0);
        line_2 = line_2 + 0xf;
        draw_text(load_text(0x2293), 0x78, line_2, 0);
        line_2 = line_2 + 0xf;
        draw_text(load_text(0x2294), 0x78, line_2, 0);
        line_2 = line_2 + 0x19;
        draw_text(load_text(0x6b), 0x78, line_2, 0);
        the_base = line_2;
        line_2 = line_2 + 0xf;
        draw_text(load_text(0x6c), 0x78, line_2, 0);
        line_2 = line_2 + 0xf;
        draw_text(load_text(0x133), 0x78, line_2, 0);
        for (row_l = 3; row_l < 6; row_l = row_l + 1) {
            draw_text(load_text(0x2237), 0xdc, (row_l - 3) * 15 + the_base, 0);
            if ((teams[player_team].insurance_premium[row_l] & 2) == 2) {
                draw_text(load_text(0x2238), 300, (row_l - 3) * 15 + the_base, 0);
            }
            if ((teams[player_team].insurance_premium[row_l] & 4) == 4) {
                draw_text(load_text(0x2239), 0x15e, (row_l - 3) * 15 + the_base, 0);
            }
        }
        line_2 = line_2 + 0x10;
        draw_text(load_text(0xc14), 0x78, line_2, 0);
    }
    else {
        draw_text(load_text(0xc08), 0x78, 100, 0);
        sprintf(the_text, load_text(0xc11), money_text(mail[team][page_choice_3].values[1]));
        line_2 = line_2 + 0x10;
        draw_text(the_text, i, line_2, 0);
        sprintf(the_text, load_text(0xc12), driver_name(mail[team][page_choice_3].values[0]));
        line_2 = line_2 + 0x10;
        draw_text(the_text, i, line_2, 0);
        line_2 = line_2 + 0x10;
        draw_text(load_text(0xc14), 0x78, line_2, 0);
    }
    line_2 = line_2 - 0x10;
    draw_coloured_panel_text(load_text(0xa18), 0x122, line_2 + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(load_text(0xa18), 0x122, line_2 + 0x32, 0);
}
