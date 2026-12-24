/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044e120.

#include "control.h"

extern unsigned int page_right_click;
extern unsigned int page_flags;
extern unsigned char page_has_icon_bar;
extern unsigned int page_width;
extern unsigned int toolbar_pictures;
extern unsigned int page_height;
extern unsigned int page_draw;
extern unsigned int page_handler;
extern unsigned int page_key_handler;
extern unsigned int page_x;
extern unsigned int focused_control;
extern unsigned int page_y;
extern unsigned int page_event;
extern unsigned int page_after_draw;
extern unsigned int panel_y;
extern unsigned int control_pictures;
extern unsigned int panel_x;
extern unsigned char ui_mode;
extern unsigned int page_is_opening;
extern unsigned int control_count;
extern unsigned int active_control;
int no_key_action(void);
int stop_page_timer(void);
int hide_control_label(void);

void start_page(unsigned int draw, unsigned int handler, unsigned int key_handler, int stop_timer)
{
    page_is_opening = 1;
    hide_control_label();
    page_has_icon_bar = 0;
    control_count = 1;
    page_flags = 0;
    page_event = 0;
    active_control = 9999;
    page_draw = draw;
    page_handler = handler;
    page_key_handler = key_handler;
    page_right_click = no_key_action;
    panel_x = 0;
    panel_y = 0;
    focused_control = 0;
    page_x = 0;
    page_y = 0;
    page_width = 0x280;
    page_height = 0x1cb;
    page_controls[0].type = 4;
    page_controls[0].left = 10;
    page_controls[0].top = 0;
    page_controls[0].right = 0xe5;
    page_controls[0].bottom = 0x13;
    page_controls[0].flags = 0;
    toolbar_pictures = control_pictures;
    if (stop_timer != 0) {
        stop_page_timer();
    }
    page_after_draw = 0;
    ui_mode = 0xb;
}
