/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005146b0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "chassis.h"
#include "car.h"
#include "text.h"

extern char target_weather;
extern unsigned char damaged_components[];
extern unsigned char text_buffer[];
extern unsigned int chosen_repair;
extern char weather_now;
extern unsigned char * component_names[];
extern unsigned int page_choice_2;
extern unsigned int app_instance;
extern unsigned char text_colour;
extern unsigned int page_choice_1;
extern unsigned int page_choice_3;
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int compound_for_weather(void);
int restore_area(int x, int y, int width, int height);
int rand();
int sprintf();

void draw_driver_comments(int redraw)
{
    unsigned int the_compound;
    char the_text[200];

    if (redraw != 0) {
        restore_area(0x33, 0x195, 300, 0x30);
    }
    text_colour = 0xdc;
    draw_text(load_text(0x1c9c), 0x33, 0x195, 0);
    text_colour = 0xb;
    if ((chassis[page_choice_1][page_choice_2].set_up_faults & 0x800) == 0x800) {
        draw_text(load_text(0x3acb), 0x6e, 0x1a5, 0);
    }
    else {
        if (chosen_repair != -1) {
            sprintf(the_text, load_text(0x1c9e),
                component_names[(unsigned char)damaged_components[chosen_repair]]);
            draw_text(the_text, 0x6e, 0x1a5, 0);
            draw_text(load_text((rand() * 3) / 0x7fff + 0x896), 0x6e, 0x1b5, 0);
        }
        else {
            the_compound = (unsigned int)cars[page_choice_3].tyres[(unsigned int)cars[page_choice_3].tyre_set].compound;
            if (compound_for_weather() != the_compound) {
                if (the_compound == 6) {
                    sprintf(the_text, load_text(0x3b68));
                }
                else {
                    sprintf(the_text, load_text(0x3b69));
                }
                draw_text(the_text, 0x6e, 0x1a5, 0);
            }
            else {
                if (weather_now == 0) {
                    sprintf(the_text, load_text((int)weather_now + 0x21ca));
                }
                else {
                    sprintf(the_text, load_text((int)target_weather + 0x21ca));
                }
                draw_text(the_text, 0x6e, 0x1a5, 0);
            }
        }
    }
    if (redraw != 0) {
        show_area(0x33, 0x195, 300, 0x30);
    }
}
