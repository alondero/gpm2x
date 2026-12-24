/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043e580.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"
#include "driver.h"

extern unsigned int page_choice_2;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_flags;
extern unsigned char * country_names[];
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
unsigned char * driver_name(int driver);
int draw_customise_driver_panel(void);
int customise_driver_panel_action(void);
int add_customise_buttons(unsigned char buttons);
int add_panel_text_field();
int sprintf();

void show_customise_driver_panel(void)
{
    int x2_3;
    int x1_3;
    char this_text[72];
    int loop;
    int y;

    x1_3 = 0x82;
    x2_3 = 0x159;
    y = 0x32;
    sprintf(this_text, load_text(0x11b2), driver_name(page_choice_2));
    open_panel(this_text, 0x220, 0x140, 8, draw_customise_driver_panel, customise_driver_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (loop = 0; loop < 6; loop = loop + 1) {
        add_panel_control(1, "", x1_3, y, 2, 0, 0xe, 0, 0x10);
        add_panel_control(2, "", x1_3 + 100, y, 2, 0, 0xe, 0, 8);
        y = y + 0x14;
    }
    y = 0x32;
    for (loop = 0; loop < 6; loop = loop + 1) {
        add_panel_control(1, "", x2_3, y, 2, 0, 0xe, 0, 0x10);
        add_panel_control(2, "", x2_3 + 100, y, 2, 0, 0xe, 0, 8);
        y = y + 0x14;
    }
    add_panel_control(0, country_names[drivers[page_choice_2].country], 0x81, 0xd1, 4, 0,
        0, 0, 0);
    add_panel_text_field(0x158, 0xb1, 0x1ec, 0xc2, 0, 0x13, driver_name(page_choice_2), 8);
    sprintf(this_text, "%d",
        (unsigned int)(unsigned char)((unsigned char (*)[0xe78])&teams[0].car_number[0])[(unsigned int)drivers[page_choice_2].team][((unsigned int)drivers[page_choice_2].seat)]);
    add_panel_text_field(0x83, 0xb3, 0xf9, 0xc3, 0, 2, this_text, 0);
    sprintf(this_text, "%d", (unsigned int)drivers[page_choice_2].age);
    add_panel_text_field(0x158, 0xd1, 0x1ec, 0xe2, 0, 2, this_text, 0);
    add_panel_control(0, "", 0x1d8, 0xeb, 1, 0, 0,
        (((drivers[page_choice_2].pays_to_drive == 0) ? -1 : 0) & 0xfffffffe) + 0x5b, 0x8000);
    add_panel_control(0, load_text(0x3ae5), 0, 0, 2, 0x6e, 1, 0, 0x4100);
    add_panel_control(0, load_text(0x3ae6), 0xf1, 0, 2, 0x6e, 1, 0, 0x5000);
    show_panel(0);
}
