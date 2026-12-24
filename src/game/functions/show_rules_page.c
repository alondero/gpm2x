/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004df7b0.

extern int page_choice_1;
int ignore_key();
int open_page();
int add_control();
int show_page();
int dim_control();
int add_icon_bar();
int draw_rules_page();
int rules_page_action();

void show_rules_page()
{
    page_choice_1 = 0;
    open_page(draw_rules_page, rules_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, "", 0x1f4, 0x199, 0, 0x4027, 0, 5, 0);
    add_control(0, "", 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
    dim_control(3, 0);
    add_icon_bar();
    show_page(0);
}
