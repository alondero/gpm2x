/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00462980.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int add_icon_bar(void);
int draw_car_design_page(void);
int car_design_page_action(void);
int show_advice_panel(int advice);

void show_car_design_page(void)
{
    control_pictures = page_button_pictures;
    load_file("general.edy", control_pictures, 0x14a0);
    load_file("des_ad.edy", control_pictures + 0x14a0, 0x14a0);
    open_page(draw_car_design_page, car_design_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x199, 5, 0x400d, 0, 1, 0);
    add_control(0, "", 0x9b, 0x7a, 0, 0x3d, 0, 0, 8);
    add_control(0, "", 0x87, 0x7a, 0, 0x2d, 0, 0, 0x10);
    add_press_hotspot(0, 0xf, 0x7c, 0x6e, 0x10);
    add_icon_bar();
    show_page(0);
    show_advice_panel(0x28);
}
