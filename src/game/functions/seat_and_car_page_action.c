/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00469d60.

extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned int active_control;
int advance_game(char key);
int show_main_page(void);
int show_driver_new_role_panel(void);
int icon_bar_action(void);
int show_swap_car_panel(void);
int open_buy_parts_page(void);

void seat_and_car_page_action(void)
{
    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        show_main_page();
        break;
    case 2:
        open_buy_parts_page();
        break;
    case 3:
    case 4:
    case 5:
        page_choice_2 = active_control - 3;
        page_choice_3 = page_choice_2;
        show_driver_new_role_panel();
        break;
    case 6:
    case 7:
    case 8:
        page_choice_2 = active_control - 6;
        page_choice_3 = page_choice_2;
        show_swap_car_panel();
        break;
    default:
        icon_bar_action();
        break;
    }
}
