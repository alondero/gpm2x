/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f81f0.

#include "window.h"
#include "control.h"

extern int page_right_click;
extern int page_flags;
extern int page_width;
extern int toolbar_pictures;
extern int page_height;
extern int page_draw;
extern int page_handler;
extern int page_key_handler;
extern int page_x;
extern int focused_control;
extern int page_y;
extern int page_event;
extern int page_after_draw;
extern int saved_screen;
extern int panel_draw;
extern int panel_handler;
extern int unread_panel_number;
extern int framebuffer;
extern int memory_dc;
extern int window_handle;
extern int control_count;
extern int current_window;
extern int kept_page_data;
extern int page_text;
void memcpy(int, int, int);

void restore_window(int window)
{
    current_window = window;
    window_handle = windows[window].handle;
    framebuffer = windows[window].framebuffer;
    memory_dc = windows[window].memory_dc;
    saved_screen = windows[window].saved_screen;
    page_right_click = windows[window].page_right_click;
    page_after_draw = windows[window].page_after_draw;
    page_draw = windows[window].page_draw;
    page_handler = windows[window].page_handler;
    page_key_handler = windows[window].page_key_handler;
    panel_draw = windows[window].panel_draw;
    panel_handler = windows[window].panel_handler;
    unread_panel_number = windows[window].unread_panel_number;
    control_count = windows[window].control_count;
    focused_control = windows[window].focused_control;
    page_flags = windows[window].page_flags;
    page_event = windows[window].page_event;
    page_x = windows[window].page_x;
    page_y = windows[window].page_y;
    page_width = windows[window].page_width;
    page_height = windows[window].page_height;
    memcpy((int)&page_controls[0], (int)(windows[window].controls), 0x2f80);
    memcpy((int)&kept_page_data, (int)(windows[window].page_data), 0x32);
    memcpy((int)&page_text, (int)(windows[window].text), 0x251c);
    toolbar_pictures = windows[window].toolbar_pictures;
}
