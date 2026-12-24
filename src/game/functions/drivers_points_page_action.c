/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ea670.

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int team_bar_shown;
extern unsigned int active_control;
int advance_game(char key);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int undim_control(int control, int redraw);
int set_up_control(int control, char *label, unsigned int key, int key_position, int picture, unsigned int flags);
int icon_bar_action(void);
int leave_results_pages(void);

void drivers_points_page_action(void)
{
    switch(active_control) {
    case 0:
        if (team_bar_shown != 0) {
            advance_game(0);
        }
        break;
    case 1:
        leave_results_pages();
        break;
    case 2:
        page_choice_1 = 1 - page_choice_1;
        if (page_choice_1 != 0) {
            set_up_control(2, "", 0x70, 0, 0xf, 0, 0);
        }
        else {
            set_up_control(2, "", 0x70, 0, 0xd, 0, 0);
        }
        show_page(0);
        break;
    case 3:
        page_choice_2 = 0x10;
        undim_control(4, 0);
        dim_control(3, 0);
        show_page(0);
        break;
    case 4:
        page_choice_2 = 0;
        undim_control(3, 0);
        dim_control(4, 0);
        show_page(0);
        break;
    default:
        icon_bar_action();
        break;
    }
}
