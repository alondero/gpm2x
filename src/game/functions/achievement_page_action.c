/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004df680.

extern short race_index;
extern int active_control;
extern short page_context;
extern unsigned char season_number;
extern int page_choice_1;
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int undim_control(int control, int redraw);
int next_event(void);
int leave_office_pages(void);
int show_achievement_graph_page(void);
int leave_results_pages(void);

void achievement_page_action(void)
{
    unsigned int last_season;

    last_season = season_number - 1;
    if ((race_index == 0) && (page_context == 10)) {
        last_season = last_season + 1;
    }
    switch(active_control) {
    case 0:
        break;
    case 1:
        if (page_context == 10) {
            next_event();
        }
        else if (page_context == 0) {
            leave_office_pages();
        }
        else {
            leave_results_pages();
        }
        break;
    case 2:
        show_achievement_graph_page();
        break;
    case 3:
        page_choice_1 = page_choice_1 + 1;
        if ((int)last_season <= page_choice_1) {
            dim_control(3, 0);
        }
        undim_control(4, 0);
        show_page(0);
        break;
    case 4:
        page_choice_1 = page_choice_1 - 1;
        if (page_choice_1 == 0) {
            dim_control(4, 0);
        }
        undim_control(3, 0);
        show_page(0);
        break;
    }
}
