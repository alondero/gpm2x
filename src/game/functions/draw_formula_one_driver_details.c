/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042a680.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "control.h"
#include "driver.h"

extern unsigned int marked_driver_row;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern unsigned char * country_names[];
int draw_text();
unsigned char * driver_name_from_byte(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int load_helmet(unsigned int driver);
int draw_box(int x, int y, int width, int height, int style);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void draw_formula_one_driver_details(int redraw)
{
    int driver;
    int this_temp;
    struct driver *driver_4;
    char this_text[200];
    int c;

    driver = 0;
    draw_box(0x24, 0x143, 0x108, 0x5f, 0);
    driver = panel_controls[marked_driver_row].value;
    driver_4 = &drivers[driver];
    text_colour = 0xdc;
    draw_text(load_text(0x268a), 0x2d, 0x14a, 6);
    c = 0x15e;
    text_colour = 0xdc;
    this_temp = draw_text(load_text(0x268c), 0x2d, c, 0);
    text_colour = 0xb;
    draw_text(driver_name_from_byte((int)driver_4->id), this_temp + 5, c, 0);
    c = c + 0x10;
    text_colour = 0xdc;
    this_temp = draw_text(load_text(0x268d), 0x2d, c, 0);
    sprintf(this_text, "%d", (unsigned int)driver_4->age);
    text_colour = 0xb;
    draw_text(this_text, this_temp + 5, c, 0);
    c = c + 0x10;
    text_colour = 0xdc;
    this_temp = draw_text(load_text(0x1c13), 0x2d, c, 0);
    text_colour = 0xb;
    draw_text(country_names[driver_4->country], this_temp + 5, c, 0);
    c = c + 0x10;
    load_helmet(driver);
    draw_picture(0, 0xde, 0x14d, 0x40, 0x40, scratch_buffer);
    if ((unsigned int)driver_4->pays_to_drive != 0){
        text_colour = 0xdc;
        this_temp = draw_text(load_text(0x276a), 0x2d, c, 0);
        text_colour = 0xb;
        draw_money("", driver_4->asking_price, this_temp + 5, c, 0);
        c = c + 0x10;
    }
    if (redraw != 0) {
        show_area(0x23, 0x143, 0x108, 0x5f);
    }
}
