/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046d620.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern short page_context;
extern unsigned char text_buffer[];
extern unsigned int app_instance;
extern unsigned char new_parts_shown;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int draw_new_parts_panel(void);
int new_parts_panel_action(void);

void show_new_parts_panel(void)
{
    int mode_2;

    mode_2 = 0;
    open_panel(load_text(0x2713), (((unsigned int)mode_2 >= 1 ? -1 : 0) & 0x20) + 0xe1, 0x120, 0, draw_new_parts_panel, new_parts_panel_action);
    add_panel_control(0, load_text(0x11de), 0, 0, 2, 99, 1, 0, 0x4100);
    add_panel_control(0, load_text(0x2714), 0, 0x28, mode_2 + 5, 0x31, 0, 0, 0x200);
    add_panel_control(0, load_text(0x2715), 0, 0x50, mode_2 + 5, 0x32, 0, 0, 0x200);
    add_panel_control(0, load_text(0x2716), 0, 0x78, mode_2 + 5, 0x33, 0, 0, 0x200);
    add_panel_control(0, load_text(0x2717), 0, 0xa0, mode_2 + 5, 0x33, 0, 0, 0x200);
    if (page_context == 5) {
        add_panel_control(0, "", 0x14, 200, 1, 0, 0, ((new_parts_shown != 0 ? -1 : 0) & 2) + 0xb, 0x8000);
    }
    else {
        add_panel_control(0, "", 0x14, 200, 1, 0, 0, ((new_parts_shown != 0 ? -1 : 0) & 2) + 0x59, 0x8000);
    }
    show_panel(0);
}
