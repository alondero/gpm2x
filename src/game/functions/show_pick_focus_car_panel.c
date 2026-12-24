/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005268a0.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort
#include "sort.h"
#include "text.h"
#include "car.h"

extern short view_car;
extern unsigned short focus_choices[];
extern short focus_choice_count;
extern short focus_choice;
extern short car_count;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int store_window(int window, unsigned int handle);
unsigned int compare_unsigned();
int disable_race_menus(void);
int draw_pick_focus_car_panel(void);
int pick_focus_car_panel_action(void);
int car_number(int car);
int qsort();

void show_pick_focus_car_panel(void)
{
    int the_car;
    struct sort_entry ranking[39];
    size_t count;

    the_car = 0;
    count = 0;
    for (; the_car < car_count; the_car = the_car + 1) {
        if ((cars[the_car].status < STATUS_NOT_RUNNING) && (the_car >= 0)) {
            ranking[count].score = car_number(the_car);
            ranking[count].item = (unsigned char)the_car;
            count = count + 1;
        }
    }
    qsort(ranking, count, 6, (void *)compare_unsigned);
    for (the_car = 0; the_car < (int)count; the_car = the_car + 1) {
        focus_choices[the_car] = (unsigned short)ranking[the_car].item;
        if (ranking[the_car].item == view_car) {
            focus_choice = (unsigned short)the_car;
        }
    }
    focus_choice_count = (unsigned short)count;
    disable_race_menus();
    open_panel(load_text(0x2687), 0x1e2, 0x170, 0, (void *)draw_pick_focus_car_panel, (void *)pick_focus_car_panel_action);
    add_panel_buttons(2);
    for (the_car = 0; the_car < (int)count; the_car = the_car + 1) {
        add_panel_hotspot(the_car, (((the_car < 0xd) - 1 & 0xcd) + 0x23) - (0xa + sizeof(char) - 1), (the_car >= 0xd ? (the_car - 0xd) * 0x10 : the_car << 4) + 0x24, 200, 0x10);
    }
    show_panel(0);
    store_window(0, main_window);
}
