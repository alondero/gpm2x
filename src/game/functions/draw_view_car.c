/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00526450.

#include "control.h"
#include "car.h"

extern unsigned short view_follows_focus;
extern short view_car;
extern unsigned char text_colour;
void restore_area();
int driver_name();
void draw_text();
void show_area(int x, int y, int width, int height);

void draw_view_car(int draw)
{
    int text;

    restore_area(page_controls[5].left + 0x44, page_controls[4].top + 4, 0x76, 0x10);
    if (view_follows_focus != 0) {
        text_colour = 0xb;
    } else {
        text_colour = 0x64;
    }
    text = driver_name(cars[view_car].driver);
    draw_text(text, page_controls[5].left + 0x44, page_controls[4].top + 4, 0);
    if (draw != 0) {
        show_area(page_controls[5].left + 0x44, page_controls[4].top + 4, 0x76, 0x10);
    }
}
