/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00410ea0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char unread_credits_flag;
extern unsigned char text_buffer[];
extern unsigned int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int show_panel(unsigned char flags);
int restart_second_timer_held(unsigned int call, unsigned int held);
int draw_credits_panel(void);
int credits_panel_action(void);
int draw_credits_text(unsigned char flags);
int find_credits_pages(void);
int disable_race_menus(void);
int hide_race_windows(void);

void show_credits_panel(void)
{

    disable_race_menus();
    hide_race_windows();
    unread_credits_flag = 0;
    find_credits_pages();
    open_panel(load_text(0x2520), 0x11a, 0x130, 0, draw_credits_panel, credits_panel_action);
    add_panel_buttons(1);
    show_panel(0);
    draw_credits_text(0);
    restart_second_timer_held(draw_credits_text, 3000);
}
