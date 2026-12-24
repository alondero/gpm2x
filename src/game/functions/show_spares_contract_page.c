/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ef440.

#include "supplier.h"
#include "settings.h"

extern short page_context;
extern int page_choice_1;
extern short player_team;
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int add_icon_bar(void);
int show_advice_panel(int advice);
int draw_spares_contract_page(void);
int spares_contract_page_action(void);

void show_spares_contract_page(void)
{
    int value;

    page_choice_1 = (int)player_team;
    if (page_context == 10) {
        open_page(draw_spares_contract_page, spares_contract_page_action, no_key_action);
    }
    else {
        open_page(draw_spares_contract_page, spares_contract_page_action, ignore_key);
    }
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (value = 0; value < 5; value = value + 1) {
        add_control(value, parts_suppliers[value].name, 0x1c, value * 0x26 + 0x58, 5, 0, 0, 0, 0);
    }
    if (page_context == 10) {
        disable_control(0);
    }
    else {
        add_icon_bar();
    }
    show_page(0);
    if ((settings.game_options & 8) != 0) {
        show_advice_panel(0x1a);
    }
}
