/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00454370.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "chassis.h"
#include "text.h"

extern int page_choice_1;
extern short page_context;
extern char text_colour;
extern int page_choice_2;
extern char text_buffer[];
extern int reported_car;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
int find_driver(unsigned int team, unsigned int seat);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int draw_car_name_strip(int control, int count);
int sprintf();

void draw_car_name_button(unsigned int redraw)
{

    int x;
    char text [40];
    int driver_number;

    driver_number = find_driver(page_choice_1, page_choice_2);
    x = 0xb8;
    reported_car = page_choice_2;
    draw_car_name_strip(4, 4);
    if (page_context == 5) {
        x = x - 0x20;
    }
    text_colour = 0xb;
    sprintf(text, "%s:", chassis[page_choice_1][page_choice_2].name);
    x = draw_text(text, x, 0x1b1, 0);
    text_colour = 100;
    if (driver_number == 0) {
        sprintf(text, load_text(0x19e8));
    }
    else {
        sprintf(text, "%s", driver_name(driver_number - 1));
    }
    draw_text(text, x, 0x1b1, 0);
    draw_control(4, redraw < 1 ? 4 : 0);
    if (redraw != 0) {
        show_area(0x2d, 0x1b1, 0x9b, 0x10);
    }
}
