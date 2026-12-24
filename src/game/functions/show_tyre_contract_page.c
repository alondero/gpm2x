/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eff60.

#include "sort.h"
#include "supplier.h"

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
int draw_tyre_contract_page(void);
int tyre_contract_page_action(void);
unsigned int compare_unsigned(unsigned int *param_1, unsigned int *param_2);
int qsort();

void show_tyre_contract_page(void)
{
    int i;
    struct sort_entry ranking[5];
    int this_y;

    for (i = 0; i < 5; i = i + 1) {
        ranking[i].item = (unsigned char)i;
        ranking[i].score = 10 - tyre_suppliers[i].quality;
    }
    qsort(ranking, 5, 6, compare_unsigned);
    page_choice_1 = (int)player_team;
    if (page_context == 10) {
        open_page(draw_tyre_contract_page, tyre_contract_page_action, no_key_action);
    }
    else {
        open_page(draw_tyre_contract_page, tyre_contract_page_action, ignore_key);
    }
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    this_y = 0x56;
    for (i = 0; i < 5; i = i + 1) {
        add_control(ranking[i].item, tyre_suppliers[(unsigned int)ranking[i].item].name, 0x1b
            , this_y, 5, 0, 0, 0, 0);
        this_y = this_y + 0x26;
    }
    if (page_context == 10) {
        disable_control(0);
    }
    else {
        add_icon_bar();
    }
    show_page(0);
    show_advice_panel(0x19);
}
