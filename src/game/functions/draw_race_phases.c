/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a4af0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "settings.h"

extern int page_draw;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int draw_race_announcement_page(void);

void draw_race_phases(int redraw)
{
    int y_2;
    int this_y;
    int count_9;
    int c;

    y_2 = 0xd7;
    this_y = y_2;
    count_9 = 0;
    if (page_draw != (void *)draw_race_announcement_page) goto end;
    if (redraw != 0) {
        restore_area(0x23, this_y, 0x82, 100);
        restore_area(0x23, this_y, 300, 0x20);
    }
    text_colour = 0xdc;
    draw_text(load_text(0x3b4e), 0x23, y_2, 0);
    y_2 = y_2 + 0x14;
    text_colour = 0xb;
    for (c = 0; c < 5; c = c + 1) {
        if (((1 << c) & (unsigned int)settings.stages_to_play) != 0) {
            draw_text(load_text(c + 0x262), 0x3c, y_2, 0);
            y_2 = y_2 + 0x10;
            count_9 = count_9 + 1;
        }
    }
    if (count_9 == 0) {
        draw_text(load_text(0x3b4f), 0x3c, y_2, 0);
    }
    if (redraw != 0) {
        show_area(0x23, this_y, 0x82, 100);
        show_area(0x23, this_y, 300, 0x20);
    }
end:;
}
