/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d7160.

extern int page_button_pictures;
extern int control_pictures;
extern unsigned char letter_font;
void show_main_page();
void random_music();
void load_file();
void leave_office_pages();

void FUN_004d7160()
{
    show_main_page();
    return;
    random_music();
    control_pictures = page_button_pictures;
    load_file("handfont.edy", (int)&letter_font, 0xe000);
    leave_office_pages();
}
