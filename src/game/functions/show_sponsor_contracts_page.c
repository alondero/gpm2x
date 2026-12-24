/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047f7e0.

extern int page_choice_2;
extern short player_team;
extern int control_count;
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int add_icon_bar(void);
int merchandise_income(int team);
int sponsorship_income(int team);
int draw_sponsor_contracts_page(void);
int sponsor_contracts_page_action(void);

void show_sponsor_contracts_page(void)
{
    int this_keys[18] = {
        0x31, 0x71, 0x32, 0x77, 0x33, 0x65, 0x34, 0x72, 0x35, 0x74, 0x36, 0x79, 0x37, 0x75, 0x38, 0x69, 0x39, 0x6f
    };
    int the_row;

    the_row = 0;
    page_choice_2 = 0;
    open_page(draw_sponsor_contracts_page, sponsor_contracts_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_control(0, "", 500, 0x199, 2, 0x4027, 1, 0xd, 0);
    if (page_choice_2 + 10 >= 0x16U) {
        dim_control(control_count - 1, 0);
    }
    add_control(0, "", 0x1ae, 0x199, 2, 0x4025, 1, 0xf, 0);
    if (page_choice_2 - 10 < 0) {
        dim_control(control_count - 1, 0);
    }
    if ((merchandise_income((int)player_team) != 0) || (sponsorship_income((int)player_team) != 0)) {
        add_control(0, "", 0x23a, 0x167, 2, 0x67, 1, 3, 0);
    }
    add_icon_bar();
    show_page(0);
}
