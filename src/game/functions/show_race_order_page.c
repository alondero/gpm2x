/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050b0c0.

extern short race_screen;
extern short page_context;
extern short race_view_on;
extern int page_choice_1;
int show_race_list_page();

void show_race_order_page()
{
    page_context = 0;
    page_choice_1 = 12;
    race_view_on = 1;
    race_screen = 4;
    show_race_list_page();
}
