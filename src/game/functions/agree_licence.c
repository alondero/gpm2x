/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047da40.

#include "text.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern unsigned char goods_wanted[];
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern unsigned char goods_flags[];
extern int show_message();
extern int licence_is_not_needed();
extern int money_text();
extern int send_mail();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

int agree_licence(int team, int goods, int amount, char races)
{
    int result_2;
    int the_position;
    char text_9[200];

    result_2 = 1;
    the_position = teams[team].position;
    if (goods_wanted[goods] == 0) {
        show_message(main_window, load_text(0x1fa4), load_title(0x1fa5), 0);
        return 0;
    }
    if ((goods_flags[goods] & 8) != 0) {
        sprintf((int)text_9, load_text(0x1fa6), money_text(amount), (unsigned char)races);
        if (show_message(main_window, (int)text_9, load_title(0x1fa5), 4) == 6) {
            teams[team].goods_state[goods] = 0x1a;
            teams[team].goods_value[goods] = amount;
            teams[team].goods_races_left[goods] = races;
            teams[team].goods_races[goods] = races;
            send_mail(team, 0, 6, 0, goods, amount, (unsigned char)races);
            return 1;
        }
        else {
            return 0;
        }
    }
    result_2 = licence_is_not_needed(team, goods);
    if (result_2 == 0) {
        sprintf((int)text_9, load_text(0x1fa7), money_text(amount), (unsigned char)races);
        if (show_message(main_window, (int)text_9, load_title(0x1fa5), 4) == 6) {
            teams[team].goods_state[goods] = 0;
            teams[team].goods_value[goods] = amount;
            teams[team].goods_races_left[goods] = races;
            teams[team].goods_races[goods] = races;
            send_mail(team, 0, 6, 1, goods, amount, (unsigned char)races);
            result_2 = 1;
        }
        else {
            result_2 = 0;
        }
    }
    else {
        show_message(main_window, load_text(0x1fa4), load_title(0x1fa5), 0);
    }
    return result_2;
}
