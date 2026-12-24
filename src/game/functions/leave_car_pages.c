/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00453950.

extern short page_context;
int show_main_page();

void leave_car_pages()
{
    page_context = 0;
    show_main_page();
}
