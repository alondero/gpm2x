/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043f200.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "driver.h"

extern int page_choice_2;
extern int panel_y;
extern unsigned char text_buffer[];
extern int panel_x;
extern int app_instance;
extern int panel_flags;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int show_panel(unsigned char flags);
unsigned char * driver_name(int driver);
int restore_screen(void);
int draw_driver_history_panel(void);
int driver_history_panel_action(void);
int add_customise_buttons(unsigned char buttons);
int add_panel_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int sprintf();

void show_driver_history_panel(void)
{
    char title [100];
    int i;

    i = 0;
    restore_screen();
    sprintf(title, load_text(0x3b32), driver_name(page_choice_2));
    open_panel(title, 0x158, 0x12e, 8, draw_driver_history_panel, driver_history_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (; i < 7; i = i + 1) {
        switch(i) {
        case 0:
            sprintf(title, "%d", (unsigned int)drivers[page_choice_2].races);
            break;
        case 1:
            sprintf(title, "%d", (unsigned int)drivers[page_choice_2].wins);
            break;
        case 2:
            sprintf(title, "%d", (unsigned int)drivers[page_choice_2].points);
            break;
        case 3:
            sprintf(title, "%d", (unsigned int)drivers[page_choice_2].poles);
            break;
        case 4:
            sprintf(title, "%d", (unsigned int)drivers[page_choice_2].fastest_laps);
            break;
        case 5:
            sprintf(title, "%d", (unsigned int)drivers[page_choice_2].points_finishes);
            break;
        case 6:
            sprintf(title, "%d", (unsigned int)drivers[page_choice_2].championships);
            break;
        }
        add_panel_text_field(0xa5, i * 0x19 + 0x3c, 0xf0, i * 0x19 + 0x50, 0, 4, title, 0);
    }
    show_panel(0);
}
