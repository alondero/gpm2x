/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00470920.

#include "text.h"
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int draw_text();
extern int draw_page_background();
extern int draw_title_text();
extern int draw_money_right();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_finance_page(void)
{
    int k;
    int amount_5;
    int *the_entries;
    int amount_8;
    int amount_3;
    int this_amount;
    int *the_ledger;
    int the_text_id;
    int n;
    int amount_4;
    int text_3;
    int amount_d;
    int unread_p;
    int amount_a;
    int amount_6;
    int amount_2;
    int m;
    int amount_10;

    m = 0x49;
    amount_4 = 0;
    amount_d = 0;
    amount_3 = 0;
    unread_p = 0;
    amount_2 = 0;
    amount_a = 0;
    this_amount = 0;
    amount_10 = 0;
    draw_page_background(0x11);
    if (page_context == 0xa) {
        draw_title_text(load_text(0x2414));
    }
    text_colour = 0xb;
    if (page_choice_1 == 0) {
        k = draw_text(load_text(0x3afe), 0x36, 0x46, 4) + 0xa;
        draw_text(load_text(0x862), k, 0x46, 6);
        the_entries = &teams[player_team].year_ledger[3];
        the_ledger = teams[player_team].year_ledger;
    }
    else {
        k = draw_text(load_text(0x3afe), 0x36, 0x46, 4) + 0xa;
        draw_text(load_text(0x863), k, 0x46, 6);
        the_entries = &teams[player_team].race_ledger[3];
        the_ledger = teams[player_team].race_ledger;
    }
    the_text_id = 0x864;
    m = 0x5a;
    text_colour = 0xdc;
    m += 0xf;
    LoadStringA(app_instance, the_text_id++, (int)text_buffer, 0xff);
    text_3 = (int)text_buffer;
    draw_text(text_3, 0x37, m, 0);
    m += 0xf;
    LoadStringA(app_instance, the_text_id++, (int)text_buffer, 0xff);
    text_3 = (int)text_buffer;
    draw_text(text_3, 0x37, m, 6);
    text_colour = 0x64;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x37, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x37, m, 0);
    m += 0xf;
    draw_text(load_text(0x276c), 0x37, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x37, m, 0);
    text_colour = 0xdc;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x37, m, 6);
    m = 0xcd;
    text_colour = 0xdc;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x37, m, 6);
    text_colour = 0x64;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x37, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x37, m, 0);
    m += 0xf;
    draw_text(load_text(0x2416), 0x37, m, 0);
    text_colour = 0xdc;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x37, m, 6);
    m = 0x12c;
    text_colour = 0xdc;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x37, m, 6);
    text_colour = 0x64;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x37, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x37, m, 0);
    text_colour = 0xdc;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x37, m, 6);
    m = 0x12c;
    text_colour = 0xdc;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 0);
    text_colour = 0x64;
    if (page_choice_1 != 0) {
        m += 0xf;
        draw_text(load_text(0x239f), 0x1a9, m, 0);
    }
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 0);
    m = 0x5a;
    text_colour = 0xdc;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 6);
    text_colour = 0x64;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 0);
    text_colour = 0xdc;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 6);
    m = 0xdc;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 6);
    text_colour = 0x64;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 0);
    text_colour = 0xdc;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 6);
    m = 0x69;
    text_colour = 0xdc;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 6);
    text_colour = 0x64;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 0);
    text_colour = 0xdc;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0x1a9, m, 6);
    the_text_id = 0x942;
    m = 0x12c;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 6);
    text_colour = 0xdc;
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 0);
    m += 0xf;
    draw_text(load_text(the_text_id++), 0xfa, m, 0);
    text_colour = 0x64;
    m += 0xf;
    draw_text(load_text(0x869), 0xfa, m, 6);
    text_colour = 0xb;
    m = 0x78;
    m += 0xf;
    amount_6 = *the_entries;
    the_entries++;
    draw_money_right("~", amount_6, 0xe1, m, 0);
    amount_4 += amount_6;
    m += 0xf;
    amount_6 = *the_entries;
    the_entries++;
    draw_money_right("~", amount_6, 0xe1, m, 0);
    amount_4 += amount_6;
    m += 0xf;
    amount_6 = the_ledger[30];
    draw_money_right("~", amount_6, 0xe1, m, 0);
    amount_4 += amount_6;
    m += 0xf;
    amount_6 = *the_entries;
    the_entries++;
    draw_money_right("~", amount_6, 0xe1, m, 0);
    amount_4 += amount_6;
    m += 0xf;
    draw_money_right("", amount_4, 0xe1, m, 0);
    m = 0xdc;
    m += 0xf;
    amount_6 = *the_entries;
    the_entries++;
    draw_money_right("~", amount_6, 0xe1, m, 0);
    amount_d += amount_6;
    m += 0xf;
    amount_6 = *the_entries;
    the_entries++;
    draw_money_right("~", amount_6, 0xe1, m, 0);
    amount_d += amount_6;
    if (page_choice_1 == 0) {
        m += 0xf;
        amount_6 = teams[player_team].year_ledger[28];
        draw_money_right("~", amount_6, 0xe1, m, 0);
    }
    else {
        m += 0xf;
        amount_6 = teams[player_team].race_ledger[28];
        draw_money_right("~", amount_6, 0xe1, m, 0);
    }
    m += 0xf;
    amount_d += amount_6;
    draw_money_right("", amount_d, 0xe1, m, 0);
    m = 0x13b;
    m += 0xf;
    amount_6 = *the_entries;
    the_entries++;
    draw_money_right("~", amount_6, 0xe1, m, 0);
    amount_3 += amount_6;
    m += 0xf;
    amount_6 = *the_entries;
    the_entries++;
    draw_money_right("~", amount_6, 0xe1, m, 0);
    m += 0xf;
    amount_3 += amount_6;
    draw_money_right("", amount_3, 0xe1, m, 0);
    m = 0x78;
    for (n = 0; n < 5; n++) {
        m += 0xf;
        amount_6 = *the_entries;
        the_entries++;
        draw_money_right("~", amount_6, 0x190, m, 0);
        amount_2 += amount_6;
    }
    m += 0xf;
    draw_money_right("", amount_2, 0x190, m, 0);
    m = 0x78;
    for (n = 0; n < 0xa; n++) {
        m += 0xf;
        amount_6 = *the_entries;
        the_entries++;
        draw_money_right("~", amount_6, 0x24e, m, 0);
        amount_a += amount_6;
    }
    m += 0xf;
    draw_money_right("", amount_a, 0x24e, m, 0);
    m = 0xeb;
    m += 0xf;
    amount_6 = *the_entries;
    the_entries++;
    draw_money_right("~", amount_6, 0x190, m, 0);
    this_amount = amount_6;
    m += 0xf;
    amount_6 = *the_entries;
    the_entries++;
    draw_money_right("~", amount_6, 0x190, m, 0);
    m += 0xf;
    this_amount += amount_6;
    draw_money_right("", this_amount, 0x190, m, 0);
    the_text_id = 0x942;
    m = 0x13b;
    m += 0xf;
    amount_6 = *the_entries;
    the_entries++;
    draw_money_right("~", amount_6, 0x190, m, 0);
    the_entries++;
    m += 0xf;
    draw_money_right("~", *the_entries, 0x190, m, 0);
    amount_6 += *the_entries;
    the_entries++;
    amount_10 += amount_6;
    m += 0xf;
    draw_money_right("", amount_10, 0x190, m, 0);
    m = 0x12c;
    m += 0xf;
    amount_8 = (int)((unsigned int)amount_d + amount_3) + amount_4;
    draw_money_right("", amount_8, 0x24e, m, 0);
    m += 0xf;
    amount_5 = (int)((unsigned int)amount_a + this_amount) + amount_10 + amount_2;
    draw_money_right("", amount_5, 0x24e, m, 0);
    if (page_choice_1 != 0) {
        if (((unsigned int)amount_8) < amount_5) {
            text_colour = 0xe0;
            m += 0xf;
            draw_money_right("- ", amount_5 - amount_8, 0x24e, m, 0);
        }
        else {
            text_colour = 0xb;
            m += 0xf;
            draw_money_right("", amount_8 - amount_5, 0x24e, m, 0);
        }
    }
    text_colour = 0xb;
    m += 0xf;
    draw_money_right("", teams[player_team].cash, 0x24e, m, 0);
}
