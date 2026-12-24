/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d0140.

#include "chassis.h"

extern unsigned char season_number;
extern short player_team;
int next_event(void);
int show_buy_parts_page(void);
int close_notice(void);

void buy_missing_chassis(void)
{
    int the_seat;
    int seat;

    the_seat = -1;
    for (seat = 0; seat < 3; seat = seat + 1) {
        if ((chassis[player_team][seat].season_built <
            (short)(unsigned short)season_number) ||
            (chassis[player_team][seat].engine_fitted == 0)) {
            the_seat = seat;
        }
    }
    close_notice();
    if (the_seat != -1) {
        show_buy_parts_page();
    }
    else {
        next_event();
    }
}
