/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ef2b0.

int no_key_action();
int call_after();
int open_page();
int add_hotspot_key();
int show_page();
int draw_old_title_page();
int leave_old_title_page();

void show_old_title_page()
{
    open_page(draw_old_title_page, leave_old_title_page, no_key_action);
    add_hotspot_key(2, 0, 0, 0x280, 0x1cc, 0x20);
    show_page(0);
    call_after(leave_old_title_page, 0xbb8);
}
