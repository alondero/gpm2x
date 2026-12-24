/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00514b30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "car.h"

extern unsigned int page_choice_3;
extern unsigned char text_buffer[];
extern char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int restore_area(int x, int y, int width, int height);
int tyre_name_string(int compound);
int sprintf();

void draw_tyre_sets(int redraw)
{
    int loop;
    int y;
    int temp;
    struct tyre_set *tyre_set;
    int string;
    char this_text[100];
    int colour;

    loop = 0;
    if (redraw != 0) {
        restore_area(0x9a, 0xdc, 0xbe, 0xb4);
        restore_area(0x32, 0xdc, 0x46, 0xb4);
    }
    y = 0x78;
    text_colour = 0xdc;
    tyre_set = &cars[page_choice_3].tyres[(unsigned int)cars[page_choice_3].tyre_set];
    y = 0xe0;
    for (; loop < 8; loop = loop + 1) {
        draw_bevel(0x99, y - 2, 0x152, y + 0x12, 0xb, 10, 0);
        if (((unsigned int)cars[page_choice_3].tyre_set == loop) &&
            ((unsigned int)tyre_set->compound != 0)) {
            text_colour = 100;
            colour = (int)text_colour;
        }
        else {
            text_colour = 0xb;
            colour = (int)text_colour;
        }
        if (loop == 7) {
            draw_text(load_text(0x1ca5), 0x33, y, 0);
        }
        else {
            sprintf(this_text, load_text(0x1ca6), loop + 1);
            temp = draw_text(this_text, 0x33, y, 0);
        }
        if ((unsigned int)cars[page_choice_3].tyres[loop].compound != 0) {
            if (loop == 7) {
                draw_text(load_text(0x1ca7), 0x9c, y, 0);
            }
            else {
                string = tyre_name_string((unsigned int)cars[page_choice_3].tyres[loop].compound);
                temp = draw_text(load_text(string), 0x9c, y, 0);
            }
            sprintf(this_text, "%d",
                (unsigned int)cars[page_choice_3].tyres[loop].laps);
            temp = draw_centred_text(this_text, 0xfa, y, 0);
            draw_bar(0x11b, y, 0x32, 0x10,
                (int)cars[page_choice_3].tyres[loop].condition, 100, 0x1c);
            sprintf(this_text, "%d %%",
                (int)cars[page_choice_3].tyres[loop].condition);
            text_colour = (unsigned char)colour;
            temp = draw_centred_text(this_text, 0x139, y, 0);
        }
        y = y + 0x16;
    }
    if (redraw != 0) {
        show_area(0x99, 0xdc, 0xbe, 0xb4);
        show_area(0x32, 0xdc, 0x50, 0xb4);
    }
}
