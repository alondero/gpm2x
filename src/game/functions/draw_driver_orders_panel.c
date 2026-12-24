/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051e690.

#include "text.h"
#include "car.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern short focus_car;
extern int panel_y;
extern int app_instance;
int draw_panel_text();
void draw_text();
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void draw_driver_orders_panel(void)
{
    int orders_o;
    int x_2;

    x_2 = draw_panel_text(load_text(0x2343), 0x14, 0x1e, 0, 0xb);
    text_colour = 0xdc;
    orders_o = cars[focus_car].orders;
    if (orders_o < 0 || orders_o > 8) {
        orders_o = 0;
        cars[focus_car].orders = orders_o;
    }
    draw_text(load_text(orders_o + 0x2134), x_2, panel_y + 0x1e, 0);
    text_colour = 0xb;
    draw_text(load_text(0x2341), 0x154, 0x12a, 0);
}
