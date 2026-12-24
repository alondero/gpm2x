/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00452e80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned int app_instance;
extern int panel_control_count;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int frame_controls(int first, int last, unsigned int flags);
int draw_engine_row(unsigned int engine, int redraw);

void draw_next_engine_panel(void)
{

    int i;

    i = 0;
    draw_panel_text(load_text(0x3afc), 0x14, 0x1e, 0, 0xdc);
    frame_controls(2, panel_control_count - 1, 0);
    for (; i < 0x10; i = i + 1) {
        draw_engine_row(i, 0);
    }
}
