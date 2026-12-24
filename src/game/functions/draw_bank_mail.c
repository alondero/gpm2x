/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004dc5f0.

#include "text.h"
#include "mail.h"
#include "team.h"

extern int page_choice_3;
extern char text_buffer[];
extern char text_colour;
extern char title_buffer[];
extern int app_instance;
extern int manager_names[];
extern int draw_text();
extern int draw_coloured_panel_text();
extern int trim_name();
extern int prefixed_money_text();
extern int prefixed_money_text_2();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_bank_mail(int team)
{
    char trimmed_2[32];
    int text_i;
    int p;
    char text_9[200];

    p = 0x7c;
    sprintf((int)text_9, load_text(0xfe8), trim_name(manager_names[teams[team].manager], (int)trimmed_2));
    draw_text((int)text_9, 0x78, p, 0);
    p += 0x10;
    switch (mail[team][page_choice_3].values[0]) {
    case 0x14:
        draw_text(load_text(0x229e), 0x78, 0x64, 0);
        if (teams[team].loan_races_left < 0x20) {
            sprintf((int)text_9, load_text(0x229f), prefixed_money_text("", mail[team][page_choice_3].values[1]));
            p += 0x10;
            draw_text((int)text_9, 0x78, p, 0);
        }
        else {
            sprintf((int)text_9, load_text(0x22a0), prefixed_money_text("", mail[team][page_choice_3].values[1]));
            p += 0x10;
            draw_text((int)text_9, 0x78, p, 0);
        }
        sprintf((int)text_9, load_text(0x22a1), prefixed_money_text("", mail[team][page_choice_3].values[2]), mail[team][page_choice_3].values[3], prefixed_money_text_2("", mail[team][page_choice_3].values[4]));
        p += 0x10;
        draw_text((int)text_9, 0x78, p, 0);
        LoadStringA(app_instance, 0xa18, (int)text_buffer, 0xff);
        text_i = (int)text_buffer;
        sprintf((int)text_9, load_title(0x22a2), text_i);
        draw_text((int)text_9, 0x78, 0x57, 0);
        break;
    case 0x15:
        draw_text(load_text(0x22a3), 0x78, 0x64, 0);
        if (teams[team].loan_races_left > 0) {
            sprintf((int)text_9, load_text(0x22a4), prefixed_money_text("", mail[team][page_choice_3].values[1]));
            p += 0x10;
            draw_text((int)text_9, 0x78, p, 0);
            sprintf((int)text_9, load_text(0x22a5), prefixed_money_text("", mail[team][page_choice_3].values[2]), mail[team][page_choice_3].values[4], prefixed_money_text_2("", mail[team][page_choice_3].values[3]));
            p += 0x10;
            draw_text((int)text_9, 0x78, p, 0);
        }
        else {
            sprintf((int)text_9, load_text(0x22a6), prefixed_money_text("", mail[team][page_choice_3].values[1]));
            p += 0x10;
            draw_text((int)text_9, 0x78, p, 0);
            p += 0x10;
            draw_text(load_text(0x22a7), 0x78, p, 0);
        }
        LoadStringA(app_instance, 0xa18, (int)text_buffer, 0xff);
        text_i = (int)text_buffer;
        sprintf((int)text_9, load_title(0x22a2), text_i);
        draw_text((int)text_9, 0x78, 0x57, 0);
        break;
    }
    draw_coloured_panel_text(text_i, 0x122, p + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(text_i, 0x122, p + 0x32, 0);
}
