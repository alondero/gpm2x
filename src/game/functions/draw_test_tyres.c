/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fb150.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "car.h"

extern int testing_car;
extern unsigned char text_buffer[];
extern char text_colour;
extern int app_instance;
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int redraw_text(unsigned int text, int x, int y, unsigned int width, unsigned int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_test_tyres(int redraw)
{

    text_colour = 0xb;
    if (cars[testing_car].tyres[0].compound == 6) {
        redraw_text(load_text(0x3b3f), 0x9d, 0x83, 100, 0);
    }
    else {
        redraw_text(load_text(0x3b3e), 0x9d, 0x83, 100, 0);
    }
    draw_bevel(0x99, 0x80, 0x104, 0x93, 10, 0xb, 0);
    if (redraw != 0) {
        show_area(0x99, 0x82, 0x69, 0x10);
    }
}
