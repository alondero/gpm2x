/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051b890.

#include "text.h"
#include "car.h"

extern short focus_car;
extern char lap_positions[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_vertical_text();
extern int draw_text();
extern int draw_line();
extern int driver_name();
extern int draw_3d_bar();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_lap_chart(void)
{
    int unread_a;
    int x;
    int h;
    int unread_k;
    int the_chart_height;
    int unread_j;
    int bar_3;
    int the_left;
    int this_y;
    char text_9[60];
    int unread_8;

    h = 0;
    unread_8 = 0;
    the_chart_height = 0x10e;
    the_left = 0x1e;
    this_y = 0x163;
    unread_a = 0x41;
    unread_k = 0;
    unread_j = 0;
    text_colour = 0xdc;
    draw_text(load_text(0x2335), 0x1e, 0x12, 9);
    x = draw_text(load_text(0x2336), 0x1e, 0x32, 9);
    text_colour = 0xe0;
    draw_text(driver_name(cars[focus_car].driver), x, 0x32, 9);
    draw_line(the_left - 6, this_y + 1, 0x212, this_y + 1, 0xa);
    draw_line(the_left - 6, this_y - the_chart_height, the_left - 6, this_y + 1, 0xa);
    for (h = 1; h < 0x53; h++) {
        if (lap_positions[h + focus_car * 0x5a] > 0x1b || cars[focus_car].lap <= h) {
            break;
        }
        bar_3 = 0x1b - lap_positions[h + focus_car * 0x5a] << 3;
        draw_3d_bar(h * 7 + 0x18, this_y, 4, -bar_3, 4, 6, 0xdc, 0xca, 0xbc);
        if ((h - 1) / 5 * 5 == h - 1) {
            text_colour = 0xdc;
            sprintf((int)text_9, "%d", lap_positions[h + focus_car * 0x5a] + 1);
            draw_text((int)text_9, h * 7 + 0x1b, 0x6e, 0);
            text_colour = 0xb;
            sprintf((int)text_9, "%d", h);
            draw_text((int)text_9, h * 7 + 0x1b, 0x168, 0);
        }
    }
    text_colour = 0xb;
    draw_text(load_text(0x2337), 0x12c, 0x179, 0);
    draw_vertical_text(load_text(0x2338), 0xb, 0xaa, 0);
}
