/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00476b50.

#include "control.h"
#include "team.h"
#include "settings.h"

extern unsigned int page_choice_1;
extern short player_team;
extern unsigned int control_count;
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_page(unsigned int flags);
int add_icon_bar(void);
unsigned int team_has_no_parts(unsigned int team);
int draw_acquire_technology_page(void);
int acquire_technology_page_action(void);
int show_advice_panel(int advice);

void show_acquire_technology_page(void)
{
    int the_values[17];
    int the_count;

    the_values[0] = 0;
    the_count = 0;
    the_values[1] = 0x31;
    the_values[2] = 0x32;
    the_values[3] = 0x33;
    the_values[4] = 0x34;
    the_values[5] = 0x35;
    the_values[6] = 0x36;
    the_values[7] = 0x37;
    the_values[8] = 0x38;
    the_values[9] = 0x71;
    the_values[10] = 0x77;
    the_values[0xb] = 0x65;
    the_values[0xc] = 0x72;
    the_values[0xd] = 0x74;
    the_values[0xe] = 0x79;
    the_values[0xf] = 0x75;
    the_values[0x10] = 0x69;
    if (player_team == 0) {
        page_choice_1 = 1;
    }
    else {
        page_choice_1 = 0;
    }
    page_choice_1 = 0xffffffff;
    open_page(draw_acquire_technology_page, acquire_technology_page_action, ignore_key);
    add_control(0, "", 500, 0x199, 2, 0x71, 0, 9, 0);
    add_control(0, "", 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
    for (; the_values[0] < 0xd; the_values[0] = the_values[0] + 1) {
        if ((player_team != the_values[0]) && (teams[the_values[0]].control != 2)) {
            if (team_has_no_parts(the_values[0]) == 0) {
                add_hotspot(the_values[0], 0x28, the_count++ * 0x10 + 0x6e, 0x14a, 0x10);
                page_controls[control_count - 1].key = the_values[the_count];
            }
        }
    }
    page_controls[1].value = the_count;
    add_icon_bar();
    show_page(0);
    if ((settings.game_options & 8) != 0) {
        show_advice_panel(0x23);
    }
}
