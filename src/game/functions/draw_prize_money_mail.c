/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004db9d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "mail.h"
#include "track.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern unsigned int page_choice_3;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char * manager_names[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
char * trim_name(char *name, char *trimmed);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();

void draw_prize_money_mail(int team)
{
    unsigned char trimmed_2[52];
    int p;
    char text_9[200];

    p = 0x7c;
    sprintf(text_9, load_text(0xfe8),
        trim_name(manager_names[teams[team].manager],
        trimmed_2));
    draw_text(text_9, 0x78, p, 0);
    p = p + 0x10;
    draw_text(load_text(0xfe6), 0x78, 100, 0);
    draw_text(load_text(0xfe7), 0x78, 0x57, 0);
    sprintf(text_9, load_text(0xfe9),
        prefixed_money_text("",
        mail[team][page_choice_3].values[0]));
    p = p + 0x10;
    draw_text(text_9, 0x78, p, 0);
    sprintf(text_9, load_text(0xfea),
        tracks[mail[team][page_choice_3].values[1]].name);
    p = p + 0x10;
    draw_text(text_9, 0x78, p, 0);
    draw_coloured_panel_text(load_text(0xfec), 0x122, p + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(load_text(0xfec), 0x122, p + 0x32, 0);
    p = p + 0x40;
    draw_text(load_text(0xfed), 0x78, p, 0);
}
