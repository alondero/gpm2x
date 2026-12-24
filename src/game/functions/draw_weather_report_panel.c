/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00511ec0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern char weather_now;
extern char target_weather;
extern short two_cars_view_on;
extern unsigned char text_buffer[];
extern char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int load_backdrop(char *name, unsigned int flags);
unsigned int load_page_picture(LPCSTR name, int x, int y, int width, int height, unsigned int flags);
int fill_area(int x, int y, int width, int height, int colour);
int sprintf();

void draw_weather_report_panel(void)
{
    int this_selected;
    char this_name[20];
    int the_table[5][5] = {{0, 0, 1, 1, 1}, {0, 0, 1, 1, 1}, {3, 3, 2, 2, 2}, {3, 3, 2, 2, 2}, {3, 3, 2, 2, 2}};
    int i;
    int j;

    text_colour = 0xb;
    if (two_cars_view_on != 0) {
        sprintf(this_name, "weatpic%d.pcx", target_weather + 1);
        i = 0x11a;
        j = 0xd4;
        load_page_picture(this_name, 0x115, 0x24, 0x140, 200, 0x14);
    }
    else {
        sprintf(this_name, "weat%d.pcx", target_weather + 1);
        load_backdrop(this_name, 0x34);
        i = 0xa1;
        j = 0x102;
    }
    fill_area(i, j, 0xa0, 0x10, 0x19);
    draw_bevel(i, j, i + 0xa0, j + 0x10, 0xb, 0xb, 0);
    text_colour = 0xb;
    this_selected = the_table[target_weather][weather_now];
    draw_text(load_text(this_selected + 0x26b6), i + 3, j + 1, 0);
}
