/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00452cb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"

extern unsigned char text_buffer[];
extern unsigned int app_instance;
extern unsigned int panel_width;
extern unsigned int panel_control_count;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int draw_next_engine_panel(void);
int next_engine_panel_action(void);

void show_next_engine_panel(void)
{
    int line = 0;
    int this_keys[16] = {
        0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x71, 0x77, 0x65, 0x72, 0x74, 0x79, 0x75, 0x69
    };

    open_panel(load_text(0x221f), 0x140, 0x180, 0, draw_next_engine_panel, next_engine_panel_action);
    add_panel_control(0, load_text(0x12f0), 0x50, 0x1a9, 2, 0x6f, 1, 0, 0x4100);
    add_panel_control(0, load_text(0x1ef1), 0x9a, 0x1a9, 4, 100, 7, 0, 0x5000);
    panel_controls[1].top = panel_controls[1].top + 2;
    panel_controls[1].bottom = panel_controls[1].bottom + 2;
    panel_controls[0].top = panel_controls[0].top + 2;
    panel_controls[0].bottom = panel_controls[0].bottom + 2;
    for (; line < 0x10; line = line + 1) {
        add_panel_hotspot(line, 0x12, line * 0x12 + 0x32, panel_width - 0x24, 0x10);
        panel_controls[panel_control_count - 1].key = this_keys[line];
    }
    show_panel(0);
}
