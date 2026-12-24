/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00530fa0.

#include "result.h"
#include "text.h"
#include "team.h"
#include "failed_qualifier.h"

extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_text();
extern int driver_name();
extern int draw_page_background();
extern int show_area();
extern int draw_failed_to_qualify_page();
extern int remove_failed_qualifiers();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void show_received_failures(int data)
{
    int x_2;
    int x_3;
    int x_4;
    int unread_n;
    int f;
    char text[200];
    int this_failures;
    struct failed_qualifier *other_name_a;
    int i;
    int y;
    struct failed_qualifier *car;
    int unread_a;

    car = (struct failed_qualifier *)data;
    other_name_a = car;
    unread_n = 0;
    x_2 = 0x32;
    x_3 = 0x9b;
    x_4 = 0xdc;
    f = 0x122;
    draw_failed_to_qualify_page();
    remove_failed_qualifiers();
    show_area(0, 0, 0x280, 0x1cc);
    return;
    draw_page_background(0x5e);
    text_colour = 0xb;
    draw_text(load_text(0x26ce), 0x32, 0x32, 6);
    text_colour = 0xdc;
    draw_text(load_text(0x26cf), 0x32, 0x46, 0);
    text_colour = 0xb;
    draw_text(load_text(0x26d0), x_2, 0x78, 0);
    draw_text(load_text(0x26d1), x_3, 0x78, 0);
    draw_text(load_text(0x26d2), x_4, 0x78, 0);
    draw_text(load_text(0x26d3), f, 0x78, 0);
    unread_a = 0;
    this_failures = car->driver;
    qualifying_times.count = qualifying_times.count - this_failures;
    car++;
    car++;
    for (i = 0; i < this_failures; i++) {
        if (i < 0x10) {
            y = (i << 4) + 0x8a;
            text_colour = car->colour;
            draw_text(driver_name(car->driver), x_2, y, 0);
            draw_text((int)(team_names + teams[car->team].name * 0x14), x_3, y, 0);
            if (car->minutes < 0 || car->minutes > 3) {
                draw_text(load_text(0x26d4), f, y, 0);
            }
            else {
                sprintf((int)text, "%.2d:%.2d.%.3d", car->minutes, car->seconds, car->fraction);
                draw_text((int)text, f, y, 0);
            }
            car++;
            sprintf((int)text, "%.2d:%.2d.%.3d", car->minutes, car->seconds, car->fraction);
            draw_text((int)text, x_4, y, 0);
            car++;
        }
    }
    car = other_name_a;
    text_colour = 0x64;
    sprintf((int)text, load_text(0x2670), car->minutes, car->seconds, car->fraction);
    draw_text((int)text, 0x32, y + 0x20, 0);
    car++;
    sprintf((int)text, load_text(0x26d5), car->minutes, car->seconds, car->fraction);
    draw_text((int)text, 0x32, y + 0x30, 0);
    show_area(0, 0, 0x280, 0x1cc);
}
