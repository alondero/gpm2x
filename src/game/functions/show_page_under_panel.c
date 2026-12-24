/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00405af0.

extern char ui_mode;
void show_page();

void show_page_under_panel(int flags)
{
    int the_ui_mode;

    the_ui_mode = ui_mode;
    ui_mode = 0xb;
    show_page(flags);
    ui_mode = the_ui_mode;
}
