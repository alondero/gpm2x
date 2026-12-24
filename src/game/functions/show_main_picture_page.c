/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004449f0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "window_place.h"
#include "settings.h"

extern unsigned short kept_button_x[];
extern unsigned short kept_button_y[];
extern unsigned char main_picture_file_before;
extern unsigned int page_choice_1;
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned int main_window;
extern unsigned int window_handle;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int draw_main_picture_page(void);
int load_main_picture_page(void);
int main_picture_page_action(void);
int main_picture_page_choice(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int disable_control(int control);
unsigned int open_window(int kind, unsigned int place, char *title, unsigned int flags, unsigned int draw, unsigned int handler, unsigned int key_handler);
int store_window(int window, unsigned int handle);
int strcpy();

void show_main_picture_page(void)
{
    int k;
    struct place place;
    RECT this_rect;

    for (k = 0; k < 0xb; k = k + 1) {
        kept_button_x[k * 2] = settings.main_button_x[k];
        kept_button_y[k * 2] = settings.main_button_y[k];
    }
    strcpy(&main_picture_file_before, settings.main_picture_file);
    control_pictures = page_button_pictures;
    load_file("general.edy", control_pictures, 0x14a0);
    load_file("cfgmain.edy", control_pictures + 0x14a0, 0xce40);
    open_page(draw_main_picture_page, main_picture_page_action, no_key_action);
    add_press_hotspot(0, 0, 0xf, 0x280, 0x1cc);
    show_page(0);
    store_window(0, main_window);
    GetWindowRect(GetDesktopWindow(), &this_rect);
    if (0x280 < this_rect.right) {
        GetWindowRect(main_window, &this_rect);
        place.y = this_rect.bottom + 2;
        place.x = ((this_rect.right - this_rect.left) - 0x23a >> 1) + this_rect.left;
    }
    else {
        place.x = place.y = 0;
    }
    place.width = 0x232;
    place.height = 0x35;
    if (open_window(10, &place, 0, 0xd4, load_main_picture_page, main_picture_page_choice, no_key_action) != 0) {
        disable_control(0);
        add_control(0, "", 5, 5, 0, 0x20, 0, 0xd, 0x81);
        add_control(0, "", 0x4b, 5, 0, 0x31, 0, 3, 0x81);
        add_control(0, "", 0x91, 5, 0, 0x32, 0, 5, 0x81);
        add_control(0, "", 0xd7, 5, 0, 0x33, 0, 7, 0x81);
        add_control(0, "", 0x11d, 5, 0, 0x34, 0, 9, 0x81);
        add_control(0, "", 0x163, 5, 0, 0x35, 0, 0xb, 0x81);
        add_control(0, "", 0x1ef, 5, 0, 0x400d, 0, 1, 0x81);
        add_control(0, "", 0x1a9, 5, 0, 0x401b, 0, 0xf, 0x81);
    }
    show_page(0);
    store_window(1, window_handle);
    SetWindowPos(window_handle, (HWND)0xffffffff, 0, 0, 0, 0, 0xb);
    page_choice_1 = 0xffffffff;
}
