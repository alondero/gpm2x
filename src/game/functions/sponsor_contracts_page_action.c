/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047fef0.

extern unsigned int sponsors_time_opened;
extern unsigned int page_choice_2;
extern unsigned int active_control;
int advance_game(char key);
int show_main_page(void);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int undim_control(int control, int redraw);
int icon_bar_action(void);
int show_sponsorship_revenue_panel(void);
int show_sponsors_time_page(void);

void sponsor_contracts_page_action(void)
{
    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        if (sponsors_time_opened == 1) {
            show_sponsors_time_page();
        }
        else {
            show_main_page();
        }
        break;
    case 4:
        show_sponsorship_revenue_panel();
        break;
    case 2:
        page_choice_2 = page_choice_2 + 10;
        if (page_choice_2 + 10 >= 0x16) {
            dim_control(active_control, 0);
        }
        undim_control(3, 0);
        show_page(0);
        break;
    case 3:
        page_choice_2 = page_choice_2 - 10;
        if ((int)(page_choice_2 - 10) < 0) {
            dim_control(active_control, 0);
        }
        undim_control(2, 0);
        show_page(0);
        break;
    default:
        icon_bar_action();
        break;
    }
}
