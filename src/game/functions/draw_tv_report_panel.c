/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00517fd0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern char weather_now;
extern unsigned char tv_report;
extern char target_weather;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int fill_rectangle(unsigned int left, int top, unsigned int right, int bottom, unsigned int colour);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, int flags);
int load_backdrop(char *name, unsigned int flags);
int activate_window(int window);
int sprintf();

void draw_tv_report_panel(void)
{
    int forecast[5][5] = {{0, 0, 1, 1, 1}, {0, 0, 1, 1, 1}, {3, 3, 2, 2, 2}, {3, 3, 2, 2, 2}, {3, 3, 2, 2, 2}};
    int top_6;
    char name[20];

    activate_window(0);
    switch ((int)(unsigned char)tv_report) {
    case 0x14:
        text_colour = 0xb;
        sprintf(name, "weat%d.pcx", target_weather + 1);
        load_backdrop(name, 0x34);
        top_6 = 0x102;
        fill_rectangle(0x9d, top_6, 0x13d, top_6 + 0x10, 0x19);
        draw_bevel(0x9d, top_6, 0x13d, top_6 + 0x10, 0xb, 0xb, 0);
        text_colour = 0xb;
        draw_text(load_text(forecast[target_weather][weather_now] + 0x26b6), 0xa0, top_6 + 1, 0);
        break;
    }
}
