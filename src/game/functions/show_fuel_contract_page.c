/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f0f90.

#include "supplier.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_3;
extern short player_team;
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int add_icon_bar(void);
int show_advice_panel(int advice);
int draw_fuel_contract_page(void);
int fuel_contract_page_action(void);
int rand();

void show_fuel_contract_page(void)
{
    page_choice_1 = (int)player_team;
    if (page_context == 10) {
        open_page(draw_fuel_contract_page, fuel_contract_page_action, no_key_action);
    }
    else {
        open_page(draw_fuel_contract_page, fuel_contract_page_action, ignore_key);
    }
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, fuel_suppliers[0].name, 0x1c, 0x57, 5, 0, 0, 0, 0);
    add_control(1, fuel_suppliers[1].name, 0x1c, 0x7f, 5, 0, 0, 0, 0);
    add_control(2, fuel_suppliers[2].name, 0x1c, 0xa7, 5, 0, 0, 0, 0);
    add_control(3, fuel_suppliers[3].name, 0x1c, 0xcf, 5, 0, 0, 0, 0);
    add_control(4, fuel_suppliers[4].name, 0x1c, 0xf7, 5, 0, 0, 0, 0);
    if (page_context == 10) {
        disable_control(0);
    }
    else {
        add_icon_bar();
    }
    page_choice_3 = (rand() * 5) / 0x7fff;
    show_page(0);
    show_advice_panel(0x1f);
}
