/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d7f00.

extern int page_choice_3;
extern int control_pictures;
extern int page_button_pictures;
extern int letter_font;
int load_file();
int show_new_mail_page();

void load_new_mail_page()
{
    control_pictures = page_button_pictures;
    load_file("handfont.edy", &letter_font, 0xe000);
    load_file("general.edy", control_pictures, 0xb9a0);
    page_choice_3 = 0;
    show_new_mail_page();
}
