/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046d8f0.

extern unsigned char session_type;
extern unsigned int page_draw;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int panel_control;
extern unsigned char new_parts_shown;
int draw_panel_control(int control, unsigned char flags);
int close_panel(unsigned char flags);
int draw_externals_page(void);
int replace_worn_parts(int team, int seat, int first_component, int end_component);
int fit_cheapest_parts(int team, unsigned int seat, int first_component, int end_component);
int fit_lowest_rated_parts(int team, unsigned int seat, int first_component, int end_component);
int fit_best_parts(int team, unsigned int seat, int first_component, int end_component);
int set_controls_on(int first, int last, int on, int style);

void new_parts_panel_action(void)
{
    unsigned int first_component;
    unsigned int end_component;

    if (new_parts_shown != 0) {
        first_component = 0;
        end_component = 0x13;
    }
    else {
        if (page_draw == draw_externals_page) {
            first_component = 0xb;
            end_component = 0x13;
        }
        else {
            first_component = 0;
            end_component = 0xb;
        }
    }
    switch(panel_control) {
    case 0:
        close_panel(0);
        break;
    case 1:
        replace_worn_parts(page_choice_1, page_choice_2, first_component, end_component);
        break;
    case 2:
        fit_lowest_rated_parts(page_choice_1, page_choice_2, first_component, end_component);
        break;
    case 3:
        fit_best_parts(page_choice_1, page_choice_2, first_component, end_component);
        break;
    case 4:
        fit_cheapest_parts(page_choice_1, page_choice_2, first_component, end_component);
        break;
    case 5:
        new_parts_shown = 1 - new_parts_shown;
        if (session_type != 0) {
            set_controls_on(panel_control, panel_control, new_parts_shown, 1);
        }
        else {
            set_controls_on(panel_control, panel_control, new_parts_shown, 0);
        }
        draw_panel_control(panel_control, 0);
        break;
    }
}
