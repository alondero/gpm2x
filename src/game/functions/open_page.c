/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044e0e0.

extern int page_is_opening;
int start_page();
int activate_window();

void open_page(int draw, int handler, int key_handler)
{
    page_is_opening = 1;
    activate_window(0);
    start_page(draw, handler, key_handler, 1);
}
