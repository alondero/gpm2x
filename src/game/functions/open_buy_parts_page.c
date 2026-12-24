/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d0100.

extern int control_pictures;
extern int page_button_pictures;
int load_file();
int show_buy_parts_page();

void open_buy_parts_page()
{
    control_pictures = page_button_pictures;
    load_file("chasbutt.edy", control_pictures, 0x2940);
    show_buy_parts_page();
}
