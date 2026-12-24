/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00514a50.

#include "car.h"

extern int page_choice_3;
extern unsigned char text_colour;
void draw_bevel();
void show_area(int, int, int, int);
void restore_area();

void draw_empty_pit_laps(int draw)
{
    int top;
    int x;
    int i;

    x = 0x4d;
    top = 0xab;
    text_colour = 0xb;
    i = 0;
    for (; i < 4; i++) {
        if (cars[page_choice_3].pit_lap[i] == 0xff) {
            restore_area(x, top, 0x28, 0x14);
            draw_bevel(x, top, x + 0x28, top + 0x12, 0xb, 0xa, 0);
        } else {
        }
        x += 0x4a;
    }
    if (draw != 0) {
        show_area(0x4d, 0xab, 0x12c, 0x1a);
    }
}
