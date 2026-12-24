/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004655a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "engine.h"
#include "chassis.h"
#include "team.h"

extern char text_buffer[];
extern short player_team;
extern int main_window;
extern int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int reload_part_pictures(void);
int book_payment(unsigned int team, int item, int amount);
unsigned char * money_text(unsigned int amount);
int chassis_cost(int team, int seat);
int chassis_order_cost(unsigned int team, int count);
int build_chassis(int team, int seat, unsigned short season);
int sprintf();

int offer_new_chassis(int team, int seat)
{
    char this_text[200];
    int the_result;
    unsigned int the_value;

    the_value = chassis_cost(team, seat);
    the_result = 0;
    if ((chassis[team][seat].season_built == -1) ||
        (0xfe <= chassis[team][seat].season_built)) {
        sprintf(this_text, load_text(0x242b), money_text(the_value));
        if (show_message(main_window, this_text, load_text(0x67), 4) == 6) {
            build_chassis(team, seat, teams[player_team].chassis_year - 0x7cc);
            book_payment((int)player_team, 0xf, chassis_order_cost(team, 1));
            book_payment((int)player_team, 0x10,
                engines[(unsigned int)teams[player_team].engine].price);
            reload_part_pictures();
            the_result = 1;
        }
    }
    else {
        the_result = 1;
    }
    return the_result;
}
