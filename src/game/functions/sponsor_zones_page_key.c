/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00479850.

#include "team.h"

extern unsigned char cheats_on;
extern short player_team;
extern unsigned int pressed_key;
int FUN_00409c40(void);
int load_backdrop(char *name, unsigned int flags);
int draw_car_sponsor(int team, int place, int position, unsigned int sponsor, int redraw);
int sign_sponsor(int sponsor, int team, int slot, int amount, unsigned int races);
int sprintf();

void sponsor_zones_page_key(void)
{
    int j;
    char name [200];

    if ((cheats_on != 0) && (0x61 <= pressed_key) && (pressed_key <= 0x7a)) {
        j = 0;
        load_backdrop("spondeal.pcx", 0x34);
        sprintf(name, "cars\\carovr%d.pcx", (unsigned int)teams[player_team].livery)
            ;
        load_backdrop(name, 0x34);
        sprintf(name, "cars\\suitcl%d.pcx", (unsigned int)teams[player_team].livery)
            ;
        load_backdrop(name, 0x74);
        for (; j < 0x16; j = j + 1) {
            sign_sponsor(pressed_key - 0x61, (int)player_team, j, 20000, 2);
            draw_car_sponsor(0, 0, j, 0xffffffff, 1);
        }
    }
    else {
        FUN_00409c40(pressed_key);
    }
    pressed_key = 0;
}
