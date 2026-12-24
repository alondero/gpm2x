/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00517190.

#include "coverage.h"
#include "window.h"
#include "control.h"

extern unsigned char shown_tv_text;
extern unsigned int effect_repeats;
extern unsigned int restart_sound;
extern unsigned int shown_tv_event;
extern unsigned char tv_report;
extern short race_view_on;
extern unsigned short race_flags;
extern unsigned int page_draw;
extern unsigned int main_window;
extern unsigned int panel_control_count;
extern unsigned int panel_flags;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int change_colours_for_report(unsigned int redraw);
int load_backdrop(char *name, unsigned int flags);
int stop_race_clock(void);
int stop_wave(void);
int hide_windows(void);
int store_window(int window, unsigned int handle);
int draw_pit_stops_page(void);
unsigned int choose_tv_event(void);
int draw_tv_report_panel(void);
int tv_report_panel_action(void);
int hold_race_buttons(void);
unsigned int tv_events_waiting(void);
int send_tv_events(void);

void show_tv_report_panel(void)
{
    int the_dead_high;
    int this_dead_low;
    int the_dispatch;

    this_dead_low = -1;
    the_dead_high = -1;
    if (((race_flags & 8) != 0) || (tv_events_waiting() == 0) || (race_view_on == 0)) goto function_done;
    if (((int)page_draw == (int)draw_pit_stops_page) || (windows[0].page_draw == (int)draw_pit_stops_page)) goto function_done;
    hold_race_buttons();
    send_tv_events();
    stop_race_clock();
    shown_tv_text = 0;
    hide_windows();
    tv_report = tv_events[0].kind;
    shown_tv_event = 0;
    open_panel("", 0, 0, 1, (void *)draw_tv_report_panel, (void *)tv_report_panel_action);
    panel_flags = panel_flags | 0x20;
    add_panel_hotspot(0, 0, 0, 0x280, 0x1cc);
    panel_controls[panel_control_count - 1].key = 0x400d;
    add_panel_hotspot(0, 0, 0, 0x280, 0x1cc);
    panel_controls[panel_control_count - 1].key = 0x4020;
    store_window(0, main_window);
    show_panel(0);
    the_dispatch = tv_report;
    goto dispatch_test;
dispatch_dead0:
    goto function_done;
dispatch_body:
    stop_wave();
    effect_repeats = 0;
    restart_sound = 0;
    change_colours_for_report(1);
    load_backdrop("tv_set.pcx", 0x20);
    if (choose_tv_event() == 0) {
        tv_report_panel_action();
    }
    goto function_done;
dispatch_dead1:
    goto function_done;
dispatch_test:
    if (the_dispatch != 0x14) goto dispatch_body;
function_done:
    ;
}
