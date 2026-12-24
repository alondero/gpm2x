/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005210b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "result.h"
#include "car.h"
#include "team.h"

extern char car_incident[];
extern unsigned char team_names;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern int app_instance;
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int text_width(int text, unsigned int font);
unsigned char * driver_name(int driver);
int draw_page_background(char background);
int retirement_reason(unsigned int incident, char *text);
int sprintf();

void draw_retirements_page(void)
{
    int this_car;
    int j;
    int i;
    int g;
    char this_text[152];
    unsigned int unread_8;
    j = 0;
    unread_8 = 0;
    draw_page_background(0x68);
    text_colour = 10;
    draw_centred_text(load_text(0x23ae), 0x13e, 0x3f, 9);
    text_colour = 0xe0;
    draw_centred_text(load_text(0x23ae), 0x140, 0x3d, 9);
    text_colour = 0xdc;
    draw_text(load_text(0x1b99), 7, 0x88, 0);
    draw_text(load_text(0x1b99), 0x145, 0x88, 0);
    draw_text(load_text(0x1b9a), 0x8e, 0x88, 0);
    draw_text(load_text(0x1b9a), 0x1cc, 0x88, 0);
    draw_text(load_text(0x22f9), 0xe4, 0x88, 0);
    draw_text(load_text(0x22f9), 0x223, 0x88, 0);
    draw_text(load_text(0x1b9c), 0x125, 0x88, 0);
    draw_text(load_text(0x1b9c), 0x263, 0x88, 0);
    for (; j < 0x1a; j++) {
        if (race_results[j].team != -1) {
            if (j >= 0xd) {
                g = 0x145;
            }
            else {
                g = 7;
            }
            i = (j >= 0xd ? (j - 0xd) * 0x10 : j << 4) + 0x98;
            for (this_car = 0; this_car < 0x27; this_car++) {
                if (cars[this_car].driver == race_results[j].driver) {
                    break;
                }
            }
            if (0x27 <= this_car) {
                continue;
            }
            {
                if ((cars[this_car].state == CAR_OUT) ||
                    (car_incident[this_car] != 0)) {
                    text_colour = 100;
                }
                else {
                    text_colour = 0xb;
                }
                if (teams[cars[this_car].team].control == 1) {
                    text_colour = 0xdc;
                }
                sprintf(this_text, "%.2d.", j + 1);
                draw_text(this_text, g, i, 0);
                draw_text(driver_name((int)race_results[j].driver), g + 0x16, i, 0);
                draw_text(&team_names +
                    (unsigned int)teams[race_results[j].team].name *
                    0x14, g + 0x87, i, 0);
                if ((cars[this_car].state == CAR_OUT) ||
                    (car_incident[this_car] != 0)) {
                    retirement_reason((int)(char)car_incident[this_car], this_text);
                }
                else {
                    sprintf(this_text, load_text(0x2333));
                }
                draw_text(this_text, g + 0xdf, i, 0);
                sprintf(this_text, "%d", (int)race_results[j].laps);
                draw_text(this_text, (g + 0x12e) - text_width(this_text, 0), i, 0);
            }
        }
    }
}
