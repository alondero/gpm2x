/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d71d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned int graphics_buffer;
extern unsigned char letter_font;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int show_mail_list_page(void);
int show_diary_page(void);
int show_rules_page(void);
int show_personnel_summary_page(void);

void open_office_page(unsigned int icon)
{
    control_pictures = page_button_pictures;
    load_file("handfont.edy", &letter_font, 0xe000);
    load_file("general.edy", control_pictures, 0xb9a0);
    load_file("resulcar.edy", graphics_buffer, 0xd4f8);
    switch(icon) {
    case 0:
        show_personnel_summary_page();
        break;
    case 1:
        show_rules_page();
        break;
    case 2:
        show_diary_page();
        break;
    case 3:
        show_mail_list_page();
        break;
    }
}
