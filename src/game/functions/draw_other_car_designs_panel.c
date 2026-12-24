/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045ed60.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern char text_buffer[];
extern unsigned int app_instance;
extern int panel_control_count;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int frame_controls(int first, int last, unsigned int flags);
int draw_other_car_designs_row(int row, int redraw);

void draw_other_car_designs_panel(void)
{

    int i;

    i = 0;
    frame_controls(2, panel_control_count - 1, 1);
    draw_panel_text(load_text(0x1ac3), 0x14, 0x1e, 0, 0xdc);
    for (; (i < 0xd && (i < panel_control_count - 2)); i = i + 1) {
        draw_other_car_designs_row(i, 0);
    }
}
