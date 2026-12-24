/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004da0b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "mail.h"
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
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();

void draw_sponsor_mail(int team)
{
    char text_9[252];
    int y_position;
    unsigned char this_temp[32];

    y_position = 0x7c;
    sprintf(text_9, load_text(0xfe8), trim_name(manager_names[teams[team].manager], this_temp));
    draw_text(text_9, 0x78, y_position, 0);
    y_position = y_position + 0x10;
    draw_text(load_text(0xbea), 0x78, 100, 0);
    sprintf(text_9, load_text(0xbeb),
        (&sponsor_names)
        [mail[team][page_choice_3].values[0]]);
    draw_text(text_9, 0x78, 0x57, 0);
    y_position = y_position + 0x10;
    draw_text(load_text(0xbec), 0x78, y_position, 0);
    sprintf(text_9, load_text(0xbed),
        prefixed_money_text("",
        mail[team][page_choice_3].values[2]),
        (unsigned int)(unsigned short)mail[team][page_choice_3].values[3]);
    y_position = y_position + 0x10;
    draw_text(text_9, 0x78, y_position, 0);
    y_position = y_position + 0x10;
    draw_coloured_panel_text((&sponsor_contact_names)
        [mail[team][page_choice_3].values[0]], 0x122, y_position + 0x20, 0xb);
    text_colour = 0xb;
    draw_text((&sponsor_contact_names)
        [mail[team][page_choice_3].values[0]], 0x122,
        y_position + 0x32, 0);
}
