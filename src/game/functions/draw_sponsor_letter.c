/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004dbcf0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "mail.h"
#include "window.h"
#include "team.h"

extern unsigned int page_choice_3;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char *sponsor_names;
extern unsigned char * manager_names[];
extern unsigned char *sponsor_contact_names;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
char * trim_name(char *name, char *trimmed);
int sprintf();

void draw_sponsor_letter(int team)
{
    unsigned char the_temp[32];
    int y;
    char this_text[200];

    y = 0x7c;
    sprintf(this_text, load_text(0xfe8), trim_name(manager_names[teams[team].manager], the_temp));
    draw_text(this_text, 0x78, y, 0);
    y = y + 0x10;
    switch (mail[team][page_choice_3].values[0]) {
    case 0:
        draw_text(load_text(4000), 0x78, 100, 0);
        sprintf(this_text, load_text(0xfa1),
            (&sponsor_names)
            [mail[team][page_choice_3].values[1]]);
        draw_text(this_text, 0x78, 0x57, 0);
        y = y + 0x10;
        draw_text(load_text(0xfa2), 0x78, y, 0);
        break;
    default:
        draw_text(load_text(0x1004), 0x78, 100, 0);
        sprintf(this_text, load_text(0x1005),
            (&sponsor_names)
            [mail[team][page_choice_3].values[1]]);
        draw_text(this_text, 0x78, 0x57, 0);
        y = y + 0x10;
        draw_text(load_text(0x1006), 0x78, y, 0);
        y = y + 0x10;
        draw_text(load_text(0x1007), 0x78, y, 0);
        y = y + 0x10;
        draw_text(load_text(0x1008), 0xdc, y, 0);
        break;
    }
    draw_coloured_panel_text((&sponsor_contact_names)
        [mail[team][page_choice_3].values[1]], 0x122,
        y + 0x20, 0xb);
    text_colour = 0xb;
    draw_text((&sponsor_contact_names)
        [mail[team][page_choice_3].values[1]], 0x122,
        y + 0x32, 0);
}
