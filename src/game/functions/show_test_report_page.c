/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fb610.

extern int main_window;
int no_key_action();
int open_page();
int add_control();
int show_page();
int store_window();
int draw_test_report_page();
int test_report_page_action();

void show_test_report_page()
{
    open_page(draw_test_report_page, test_report_page_action, no_key_action);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    show_page(0);
    store_window(0, main_window);
}
