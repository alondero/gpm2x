/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f9f00.

extern int page_button_pictures;
extern int control_pictures;
int load_file();
void show_testing_page();

void open_testing_page()
{
    control_pictures = page_button_pictures + 0x400;
    load_file("testbutt.edy", control_pictures, 0xce40);
    show_testing_page();
}
