/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042bf70.

#include "part.h"

extern char original_manager_names[];
extern char invented_names[];
extern char tick_cross_pictures[];
extern short player_team;
extern char menu_mode;
extern unsigned char part_count[];
extern char *short_rating_bars[];
extern int rating_bars[];
extern char *long_rating_bars[];
extern int ability_names[];
extern int morale_names[];
extern int supplier_bars[];
extern int manager_names[];
extern int side_pod_names[];
extern int front_wing_names[];
extern int rear_wing_names[];
extern int stepped_bottom_names[];
extern int skirt_names[];
extern int vane_names[];
extern int fuel_tank_names[];
extern int nose_cone_names[];
extern int sponsor_names[];
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int load_file();
extern int load_backdrop();
extern int load_main_buttons();
extern int load_large_buttons();
extern int reset_game_data();
extern int set_part_scores();
extern int keep_original_names();
extern int load_names_file();
extern int trim_name();
extern int name_suppliers();
extern int strcpy();
extern int strlen();

void prepare_game_data(void)
{
    int j;
    int i;
    int extra_cost;
    int unread_m[30] = {0xa, 5, 5, 5, 0xa, 0xa, 5, 5, 5, 0xa, 0xa, 0xa, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
    int last_multiple;
    int the_cost;
    int cost_step;
    int unread_9[20] = {1, 2, 2, 2, 1, 4, 2, 3, 4, 3, 2, 3};
    char whole_bar[6] = {0x80, 0x80, 0x80, 0x80, 0x80, 0};
    int this_parts_in_step;
    char half_bars[10][6] = {
        {0x81, 0},
        {0x80, 0},
        {0x80, 0x81, 0},
        {0x80, 0x80, 0},
        {0x80, 0x80, 0x81, 0},
        {0x80, 0x80, 0x80, 0},
        {0x80, 0x80, 0x80, 0x81, 0},
        {0x80, 0x80, 0x80, 0x80, 0},
        {0x80, 0x80, 0x80, 0x80, 0x81, 0},
        {0x80, 0x80, 0x80, 0x80, 0x80, 0},
    };

    player_team = 0;
    load_file("tickcros.edy", (int)tick_cross_pictures, 0x10e0);
    load_names_file();
    keep_original_names();
    for (i = 0; i < 0x32; i++) {
        trim_name((int)(invented_names + i * 0x14), (int)(invented_names + i * 0x14));
    }
    for (i = 0; i < 0x1a; i++) {
        trim_name(sponsor_names[i], sponsor_names[i]);
    }
    for (i = 0; i < 0xd; i++) {
        trim_name(manager_names[i], manager_names[i]);
        trim_name((int)(original_manager_names + i * 0x14), (int)(original_manager_names + i * 0x14));
    }
    for (i = 0; i < 5; i++) {
        strcpy(short_rating_bars[i], (int)whole_bar);
        short_rating_bars[i][i + 1] = 0;
        strcpy(morale_names[i], short_rating_bars[i]);
    }
    for (i = 0; i < 0xa; i++) {
        strcpy(rating_bars[i], (int)half_bars[i]);
        strcpy(ability_names[i], rating_bars[i]);
        strcpy(supplier_bars[i], rating_bars[i]);
        strcpy(long_rating_bars[i], rating_bars[i]);
        for (j = 0; strlen(rating_bars[i]) > j; j++) {
            long_rating_bars[i][j] = long_rating_bars[i][j] + 2;
        }
    }
    name_suppliers();
    for (j = 0; j < 0x13; j++) {
        this_parts_in_step = 3;
        last_multiple = 2;
        switch (j) {
        case 0:
            the_cost = 0x1f4;
            cost_step = 0xc8;
            extra_cost = 0x3e8;
            this_parts_in_step = 4;
            break;
        case 1:
            the_cost = 0xfa;
            cost_step = 0x32;
            extra_cost = 0x32;
            this_parts_in_step = 2;
            break;
        case 2:
            the_cost = 0x1388;
            cost_step = 0x3e8;
            extra_cost = 0x3e8;
            break;
        case 3:
            the_cost = 0x3e8;
            cost_step = 0x1f4;
            extra_cost = 0xfa;
            break;
        case 4:
            the_cost = 0x1f4;
            cost_step = 0x96;
            extra_cost = 0x64;
            break;
        case 5:
            the_cost = 0x3e8;
            cost_step = 0x9c4;
            extra_cost = 0x7d0;
            this_parts_in_step = 4;
            break;
        case 6:
            the_cost = 0x2ee;
            cost_step = 0x64;
            extra_cost = 0x64;
            this_parts_in_step = 4;
            break;
        case 8:
            the_cost = 0xfa;
            cost_step = 0x64;
            extra_cost = 0xfa;
            this_parts_in_step = 4;
            break;
        case 7:
            the_cost = 0x1f4;
            cost_step = 0x64;
            extra_cost = 0x3e8;
            break;
        case 9:
            the_cost = 0x1f4;
            cost_step = 0xfa;
            extra_cost = 0xc8;
            break;
        case 0xa:
            the_cost = 0xbb8;
            cost_step = -0x64;
            extra_cost = 0;
            break;
        case 0xb:
            the_cost = 0x1f4;
            cost_step = 0xa0;
            extra_cost = 0;
            break;
        case 0xc:
            the_cost = 0xfa;
            cost_step = 0x32;
            extra_cost = 0x64;
            break;
        case 0xd:
        case 0xe:
            the_cost = 0x157c;
            cost_step = 0x7d0;
            extra_cost = 0;
            last_multiple = 1;
            break;
        case 0xf:
            the_cost = 0xfa;
            cost_step = 0xfa;
            extra_cost = 0;
            last_multiple = 1;
            break;
        case 0x10:
            the_cost = 0;
            cost_step = 0x4e20;
            extra_cost = 0;
            last_multiple = 1;
            break;
        case 0x11:
            the_cost = 0;
            cost_step = 0x5dc;
            extra_cost = 0;
            last_multiple = 1;
            break;
        case 0x12:
            the_cost = 0x1388;
            cost_step = 0x1f4;
            extra_cost = 0;
            last_multiple = 1;
            break;
        }
        parts[j * 16].cost = the_cost;
        for (i = 1; i < 0xf; i++) {
            parts[(j << 4) + i].cost = parts[((j << 4) + i) - 1].cost + cost_step;
            if (i % this_parts_in_step == 0) {
                parts[(j << 4) + i].cost += extra_cost;
            }
        }
        parts[j * 16 + 15].cost = parts[j * 16 + 14].cost * last_multiple;
    }
    parts[part_count[15] + 239].cost = 0;
    set_part_scores();
    for (i = 0; i < 0x10; i++) {
        if (*(char *)(side_pod_names[i]) == 0x2d) {
            parts[i + 176].score = 0xffff;
            parts[i + 176].cost = -1;
        }
        if (*(char *)(front_wing_names[i]) == 0x2d) {
            parts[i + 208].score = 0xffff;
            parts[i + 208].cost = -1;
        }
        if (*(char *)(rear_wing_names[i]) == 0x2d) {
            parts[i + 224].score = 0xffff;
            parts[i + 224].cost = -1;
        }
        if (*(char *)(vane_names[i]) == 0x2d) {
            parts[i + 272].score = 0xffff;
            parts[i + 272].cost = -1;
        }
        if (*(char *)(skirt_names[i]) == 0x2d) {
            parts[i + 256].score = 0xffff;
            parts[i + 256].cost = -1;
        }
        if (*(char *)(stepped_bottom_names[i]) == 0x2d) {
            parts[i + 240].score = 0xffff;
            parts[i + 240].cost = -1;
        }
        if (*(char *)(nose_cone_names[i]) == 0x2d) {
            parts[i + 288].score = 0xffff;
            parts[i + 288].cost = -1;
        }
        if (*(char *)(fuel_tank_names[i]) == 0x2d) {
            parts[i + 160].score = 0xffff;
            parts[i + 160].cost = -1;
        }
    }
    reset_game_data();
    load_backdrop("dumgame.pcx", 0x104);
    menu_mode = 0xb;
    load_main_buttons();
    load_large_buttons();
}
