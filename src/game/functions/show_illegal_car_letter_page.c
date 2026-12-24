/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00425900.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int illegal_letter_number;
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned char letter_font;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int draw_illegal_car_letter_page(void);
int illegal_car_letter_page_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);

void show_illegal_car_letter_page(int letter_number)
{
    control_pictures = page_button_pictures;
    load_file("handfont.edy", &letter_font, 0xe000);
    load_file("lettbutt.edy", control_pictures, 0x6000);
    illegal_letter_number = letter_number;
    open_page(draw_illegal_car_letter_page, illegal_car_letter_page_action, no_key_action);
    add_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 3, 0);
    if (letter_number == 10) {
        add_control(0, "", 500, 0x199, 2, 0x72, 1, 1, 0);
    }
    show_page(0);
}
