/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041fd80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "staff.h"

extern char unsaved_changes;
extern int letter_y;
extern int offer_control_count;
extern int control_pictures;
extern int page_subject;
extern int page_button_pictures;
extern char staff_kind;
extern int control_count;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int ignore_key(void);
int draw_staff_offer_page(void);
int staff_offer_page_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_page(unsigned int flags);
int add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int sprintf();

void show_staff_offer_page(void)
{
    char text [132];

    control_pictures = page_button_pictures;
    load_file("persbutt.edy", control_pictures, 0x5280);
    unsaved_changes = 1;
    letter_y = 0xf4;
    open_page(draw_staff_offer_page, staff_offer_page_action, ignore_key);
    add_control(0, "", 0x21f, 0x195, 2, 0x400d, 1, 5, 0);
    switch(staff_kind) {
    case 4:
        sprintf(text, "%ld", designers[page_subject].salary);
        add_text_field(0x225, 0x104, 0x264, 0x114, 0, 9, text, 0x100);
        sprintf(text, "%d", designers[page_subject].contract_length);
        add_text_field(0x247, 0x11c, 0x264, 300, 0, 2, text, 0x100);
        sprintf(text, "%ld", designers[page_subject].race_bonus);
        add_text_field(0x21a, 0x138, 0x264, 0x148, 0, 8, text, 0x100);
        sprintf(text, "%ld", designers[page_subject].championship_bonus);
        add_text_field(0x21a, 0x14c, 0x264, 0x15c, 0, 8, text, 0x100);
        break;
    case 5:
        sprintf(text, "%ld", engineers[page_subject].salary);
        add_text_field(0x225, 0x104, 0x264, 0x114, 0, 9, text, 0x100);
        sprintf(text, "%d", engineers[page_subject].contract_length);
        add_text_field(0x247, 0x11c, 0x264, 300, 0, 2, text, 0x100);
        sprintf(text, "%ld", engineers[page_subject].race_bonus);
        add_text_field(0x21a, 0x138, 0x264, 0x148, 0, 8, text, 0x100);
        sprintf(text, "%ld", engineers[page_subject].championship_bonus);
        add_text_field(0x21a, 0x14c, 0x264, 0x15c, 0, 8, text, 0x100);
        break;
    case 6:
        sprintf(text, "%ld", mechanics[page_subject].salary);
        add_text_field(0x225, 0x104, 0x264, 0x114, 0, 9, text, 0x100);
        sprintf(text, "%d", mechanics[page_subject].contract_length);
        add_text_field(0x247, 0x11c, 0x264, 300, 0, 2, text, 0x100);
        sprintf(text, "%ld", mechanics[page_subject].race_bonus);
        add_text_field(0x21a, 0x138, 0x264, 0x148, 0, 8, text, 0x100);
        sprintf(text, "%ld", mechanics[page_subject].championship_bonus);
        add_text_field(0x21a, 0x14c, 0x264, 0x15c, 0, 8, text, 0x100);
        break;
    case 7:
        sprintf(text, "%ld", commercial_managers[page_subject].salary);
        add_text_field(0x225, 0x104, 0x264, 0x114, 0, 9, text, 0x100);
        sprintf(text, "%d", commercial_managers[page_subject].contract_length);
        add_text_field(0x247, 0x11c, 0x264, 300, 0, 2, text, 0x100);
        sprintf(text, "%ld", (unsigned int)commercial_managers[page_subject].commission);
        add_text_field(0x21a, 0x138, 0x264, 0x148, 0, 2, text, 0x100);
        add_hotspot(0, 0xd7, 0xb2, 1, 1);
        break;
    }
    add_control(0, "", 0x1d9, 0x195, 2, 0, 1, 7, 0);
    offer_control_count = control_count;
    show_page(0);
}
