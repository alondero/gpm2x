/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004452f0.

#include "settings.h"

extern int main_button_pictures;
extern unsigned int large_buttons;
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);

void draw_main_button(int button)
{
    if (button < 9) {
        draw_shadowed_picture(button * 2 + 1, (int)settings.main_button_x[button],
            (int)settings.main_button_y[button], 0x3c, 0x2c, main_button_pictures);
    }
    else {
        draw_shadowed_picture((button - 8) * 2 + 1, (int)settings.main_button_x[button],
            (int)settings.main_button_y[button], 0x3c, 0x2c, large_buttons);
    }
}
