/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00445730.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "driver.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern unsigned int panel_flags;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_area(unsigned int value, unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
int show_panel(unsigned char flags);
int draw_swap_drivers_panel(void);
int swap_drivers_panel_action(void);
int disable_control(int control);

void show_swap_drivers_panel(void)
{
    int saved_control;
    int bottom;
    int this_loop;
    unsigned char *out_2;
    int top_6;
    int the_saved_type;

    this_loop = 0;
    top_6 = 0x7d;
    bottom = top_6 + 0xd2;
    out_2 = (unsigned char *)scratch_buffer;
    page_choice_1 = 0;
    page_choice_2 = 0xffffffff;
    page_choice_3 = 0xffffffff;
    for (; this_loop < 0x4e; this_loop = this_loop + 1) {
        *out_2 = drivers[this_loop].team;
        out_2 = out_2 + 1;
        *out_2 = drivers[this_loop].seat;
        out_2 = out_2 + 1;
    }
    control_pictures = page_button_pictures;
    load_file("abort.edy", control_pictures, 0x3de0);
    open_panel(load_text(0x1249), 0x260, 0x168, 0, draw_swap_drivers_panel, swap_drivers_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    panel_flags = panel_flags | 0x20;
    saved_control = panel_x;
    the_saved_type = panel_y;
    panel_y = 0;
    panel_x = panel_y;
    add_panel_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_panel_control(0, "", 500, 0x199, 2, 0x401b, 1, 3, 0);
    add_panel_control(0, "", 0x1ae, 0x199, 2, 0x61, 1, 5, 0);
    panel_x = saved_control;
    panel_y = the_saved_type;
    page_choice_2 = 0;
    page_choice_3 = 0;
    add_panel_area(1, 0xbe, top_6, 0x145, bottom);
    add_panel_area(2, 0x14a, top_6, 0x1d1, bottom);
    add_panel_area(3, 0x1d6, top_6, 0x24a, bottom);
    disable_control(2);
    show_panel(0);
}
