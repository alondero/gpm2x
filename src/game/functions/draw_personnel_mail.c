/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d8ab0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "mail.h"
#include "window.h"
#include "driver.h"

extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int page_choice_3;
extern unsigned char text_buffer[];
extern unsigned char *sponsor_names;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
int find_driver(unsigned int team, unsigned int seat);
int sprintf();
int strcpy();

void draw_personnel_mail(int team)
{
    unsigned int flag;
    int y;
    unsigned int contract_races;
    char the_text[300];
    int the_driver;

    y = 0x6e;
    draw_text(load_text(0xa14), 0x78, 100, 0);
    sprintf(the_text, load_text(0xa15),
        (&sponsor_names)
        [*(int *)mail[team][page_choice_3].values]);
    draw_text(the_text, 0x78, 0x57, 0);
    y = y + 0x14;
    draw_text(load_text(0x8fd), 0x78, y, 0);
    flag = *(unsigned int *)&mail[team][page_choice_3].values[1];
    if ((flag & 1) != 0) {
        y = y + 0x10;
        draw_text(load_text(0x66), 0x96, y, 0);
    }
    if ((flag & 2) != 0) {
        y = y + 0x10;
        draw_text(load_text(0x67), 0x96, y, 0);
    }
    if ((flag & 4) != 0) {
        y = y + 0x10;
        draw_text(load_text(0x68), 0x96, y, 0);
    }
    if ((flag & 8) != 0) {
        y = y + 0x10;
        draw_text(load_text(0x69), 0x96, y, 0);
    }
    if ((flag & 0x10) != 0) {
        y = y + 0x10;
        draw_text(load_text(0x134), 0x96, y, 0);
        contract_races = (unsigned int)drivers[find_driver(team, 0) - 1].contract_races_left;
        sprintf(the_text, load_text(0xa16), contract_races);
        if (contract_races == 1) {
            strcpy(the_text, load_text(0x8fc));
        }
        draw_text(the_text, 0x10e, y, 0);
    }
    if ((flag & 0x20) != 0) {
        y = y + 0x10;
        draw_text(load_text(0x135), 0x96, y, 0);
        contract_races = (unsigned int)drivers[find_driver(team, 1) - 1].contract_races_left;
        sprintf(the_text, load_text(0xa16), contract_races);
        if (contract_races == 1) {
            strcpy(the_text, load_text(0x8fc));
        }
        draw_text(the_text, 0x10e, y, 0);
    }
    if ((flag & 0x40) != 0) {
        y = y + 0x10;
        draw_text(load_text(0x136), 0x96, y, 0);
        the_driver = find_driver(team, 2) - 1;
        if (the_driver >= 0) {
            contract_races = (unsigned int)drivers[the_driver].contract_races_left;
            sprintf(the_text, load_text(0xa16), contract_races);
            if (contract_races == 1) {
                strcpy(the_text, load_text(0x8fc));
            }
            draw_text(the_text, 0x10e, y, 0);
        }
    }
    y = y + 0x10;
    draw_text(load_text(0x8fe), 0x78, y, 0);
    draw_coloured_panel_text(load_text(0xa18), 0x122, y + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(load_text(0xa18), 0x122, y + 0x32, 0);
}
