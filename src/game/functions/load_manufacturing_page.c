/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004618a0.

extern int page_choice_1;
extern int page_choice_2;
extern int control_pictures;
extern int page_button_pictures;
extern int graphics_buffer;
int load_file();
int show_manufacturing_page();

void load_manufacturing_page()
{
    page_choice_1 = 0;
    page_choice_2 = 9;
    control_pictures = page_button_pictures;
    load_file("pitbutts.edy", page_button_pictures, 0x7bc0);
    load_file("flasks.edy", graphics_buffer, 0xa00);
    show_manufacturing_page();
}
