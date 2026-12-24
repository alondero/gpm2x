/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00451140.

#include "control.h"

extern int icon_bar_pictures;
extern int control_count;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);

void draw_icon_bar_controls(void)
{
    int i;
    int control;

    control = 0;
scan:
    control = control + 1;
    if (page_controls[control].value < 100) goto scan;
    i = 0;
    for (; ((i < 10 && (control < control_count))); i = i + 1) {
        if (page_controls[control].value < 100) break;
        draw_picture(page_controls[control].pressed_picture,
            page_controls[control].left,
            page_controls[control].top, 0x14, 0x14, icon_bar_pictures);
        control = control + 1;
    }
}
