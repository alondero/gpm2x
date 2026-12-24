/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004dc120.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "mail.h"
#include "team.h"

extern unsigned int page_choice_3;
extern unsigned char commercial_manager_names;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char * manager_names[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
int find_commercial_manager(int team);
char * trim_name(char *name, char *trimmed);
int goods_name(int goods, char *text);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();

void draw_merchandise_mail(int team)
{
    unsigned char manager[32];
    char unused_14[68];
    int other_name;
    int row_2;
    unsigned char the_temp2[100];
    char text_9[252];

    row_2 = 0x7c;
    sprintf(text_9, load_text(0xfe8), trim_name(manager_names[teams[team].manager], manager));
    draw_text(text_9, 0x78, row_2, 0);
    row_2 = row_2 + 0x10;
    switch ((unsigned int)mail[team][page_choice_3].values[0]) {
    case 0:
    case 1:
        if (mail[team][page_choice_3].values[0] == 1) {
            draw_text(load_text(0x100e), 0x78, 100, 0);
        }
        else {
            draw_text(load_text(0x2411), 0x78, 100, 0);
        }
        goods_name(mail[team][page_choice_3].values[1], the_temp2);
        sprintf(text_9, load_text(0x100f), the_temp2);
        row_2 = row_2 + 0x10;
        draw_text(text_9, 0x78, row_2, 0);
        sprintf(text_9, load_text(0x1010),
            mail[team][page_choice_3].values[3]);
        row_2 = row_2 + 0x10;
        draw_text(text_9, 0x78, row_2, 0);
        if (mail[team][page_choice_3].values[0] == 1) {
            sprintf(text_9, load_text(0x1011),
                prefixed_money_text("",
                mail[team][page_choice_3].values[2]));
        }
        else {
            sprintf(text_9, load_text(0x1015),
                prefixed_money_text("",
                mail[team][page_choice_3].values[2]));
        }
        row_2 = row_2 + 0x10;
        draw_text(text_9, 0x78, row_2, 0);
        other_name = (int)(&commercial_manager_names + find_commercial_manager(team) * 0x14);
        sprintf(text_9, load_text(0x1012), other_name);
        draw_text(text_9, 0x78, 0x57, 0);
        row_2 = row_2 + 0x20;
        break;
    }
    draw_coloured_panel_text(other_name, 0x122, row_2 + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(other_name, 0x122, row_2 + 0x32, 0);
}
