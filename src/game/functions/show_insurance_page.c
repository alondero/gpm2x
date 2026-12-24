/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00472180.
//
// (&seat)[0] adds no code. The exact code loads seat before player_team. The policy was tried as int, unsigned, char,
// single bits and a record for each seat, with every sign and order of the declarations; all load the team first.

#include "team.h"
#include "settings.h"

extern int page_choice_2;
extern int page_choice_3;
extern char insurance_before;
extern char insurance_page_action[];
extern int control_pictures;
extern int page_choice_1;
extern char ignore_key[];
extern char draw_insurance_page[];
extern int page_button_pictures;
extern char insurance_before_3;
extern char insurance_before_2;
extern char insurance_page_seen;
extern short player_team;
extern int load_file();
extern int find_driver();
extern int open_page();
extern int add_control();
extern int show_page();
extern int add_icon_bar();
extern int work_out_insurance();
extern int show_advice_panel();

void show_insurance_page(void)
{
    int the_row_y[3];
    int the_x;
    int x;
    int i;
    int seat;

    i = 0x69;
    x = 0xb9;
    the_x = 0x110;
    the_row_y[0] = 0x68;
    the_row_y[1] = 0x9a;
    the_row_y[2] = 0xcc;
    if (insurance_page_seen == 0) {
        insurance_before = teams[player_team].insurance_policy[0];
        insurance_before_2 = teams[player_team].insurance_policy[1];
        insurance_before_3 = teams[player_team].insurance_policy[2];
        insurance_page_seen = 1;
    }
    page_choice_1 = find_driver(player_team, 0) - 1;
    page_choice_2 = find_driver(player_team, 1) - 1;
    page_choice_3 = find_driver(player_team, 2) - 1;
    work_out_insurance(player_team);
    control_pictures = page_button_pictures;
    load_file("okadvice.edy", control_pictures, 0x2940);
    open_page((int)draw_insurance_page, (int)insurance_page_action, (int)ignore_key);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (seat = 0; seat < 3; seat++) {
        add_control(0, "", i, the_row_y[seat], 1, 0, 0, ((teams[player_team].insurance_policy[(&seat)[0]] & 1) != 0 && find_driver(player_team, seat) != 0 ? 2 : 0) + 0x59, 0x8000);
        add_control(0, "", x, the_row_y[seat], 1, 0, 0, ((teams[player_team].insurance_policy[(&seat)[0]] & 2) != 0 && find_driver(player_team, seat) != 0 ? 2 : 0) + 0x59, 0x8000);
        add_control(0, "", the_x, the_row_y[seat], 1, 0, 0, ((teams[player_team].insurance_policy[(&seat)[0]] & 4) != 0 && find_driver(player_team, seat) != 0 ? 2 : 0) + 0x59, 0x8000);
    }
    add_icon_bar();
    show_page(0);
    if ((settings.game_options & 8) != 0) {
        show_advice_panel(0x24);
    }
}
