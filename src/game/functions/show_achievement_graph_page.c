/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e2cc0.

extern int page_choice_2;
int ignore_key();
int open_page();
int add_control();
int show_page();
int draw_achievement_graph_page();
int achievement_graph_page_action();

void show_achievement_graph_page()
{
    page_choice_2 = 0;
    open_page(draw_achievement_graph_page, achievement_graph_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, "", 0x23a, 0x167, 0, 0x67, 0, 9, 0);
    show_page(0);
}
