/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00414700.

#define WIN32_LEAN_AND_MEAN
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strchr
#undef strcpy
#include "text.h"
#include "control.h"

extern char text_colour;
extern char title_buffer[];
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
unsigned int signed_person(int team, int role);
int find_driver(unsigned int team, unsigned int seat);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int strchr();
int strcpy();

void draw_signed_driver(unsigned int team, int seat, int redraw)
{
    int first_8;
    int right_3;
    int x;
    char the_shown_name[200];
    int the_old_colour;
    int driver_2;

    first_8 = find_driver(team, seat) - 1;
    right_3 = page_controls[seat + 4].right + 3;
    x = right_3;
    the_old_colour = (int)text_colour;
    driver_2 = first_8;
    if (redraw != 0) {
        restore_area(x, 0x192, 100, 0x10);
    }
    text_colour = 0xb;
    driver_2 = 0xffffffff;
    driver_2 = signed_person(team, seat);
    if (driver_2 == -1) {
        draw_text(load_title(0x21ff), x, 0x192, 0);
    }
    else {
        if (strchr((char *)driver_name(driver_2), 0x20) == (char *)0x0) {
            strcpy(the_shown_name, (char *)driver_name(driver_2));
        }
        else {
            strcpy(the_shown_name, strchr((char *)driver_name(driver_2), 0x20) + 1);
        }
        draw_text(the_shown_name, x, 0x192, 0);
    }
    text_colour = (unsigned char)the_old_colour;
    if (redraw != 0) {
        show_area(x, 0x192, 100, 0x10);
    }
}
