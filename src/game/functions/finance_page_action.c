/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00472080.

extern short page_context;
extern int page_choice_1;
extern int active_control;
int advance_game(char key);
int show_page(unsigned int flags);
int set_up_control(int control, char *label, unsigned int key, int key_position, int picture, unsigned int flags);
int icon_bar_action(void);
int leave_finance_pages(void);
int next_event(void);

void finance_page_action(void)
{
    switch (active_control) {
    case 0:
        if (page_context != 10) {
            advance_game(0);
        }
        break;
    case 1:
        if (page_context == 10) {
            next_event();
        }
        else {
            leave_finance_pages();
        }
        break;
    case 2:
        page_choice_1 = 1 - page_choice_1;
        if (page_choice_1 != 0) {
            set_up_control(2, "", 0x6f, 0, 3, 0, 0);
        }
        else {
            set_up_control(2, "", 0x6f, 0, 5, 0, 0);
        }
        show_page(0);
        break;
    default:
        icon_bar_action();
        break;
    }
}
