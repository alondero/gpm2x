/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f7d80.

#include "window.h"
#include "control.h"

extern int main_framebuffer;
extern int page_right_click;
extern int page_flags;
extern int page_width;
extern char page_text;
extern char kept_page_data;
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
extern int main_saved_screen;
extern int saved_screen;
extern int panel_draw;
extern int panel_handler;
extern int unread_panel_number;
extern int framebuffer;
extern int main_memory_dc;
extern char ui_mode;
extern int main_window;
extern int memory_dc;
extern int control_count;
extern int active_control;
int memcpy();

void store_window(int window, unsigned int handle)
{
    if (window == 0) {
        windows[window].handle = main_window;
        windows[window].framebuffer = main_framebuffer;
        windows[window].saved_screen = main_saved_screen;
        windows[window].memory_dc = main_memory_dc;
    }
    else {
        windows[window].handle = handle;
        windows[window].memory_dc = memory_dc;
        windows[window].framebuffer = framebuffer;
        windows[window].saved_screen = saved_screen;
    }
    windows[window].in_use = 1;
    windows[window].page_right_click = page_right_click;
    windows[window].page_after_draw = page_after_draw;
    windows[window].page_draw = page_draw;
    windows[window].page_handler = page_handler;
    windows[window].page_key_handler = page_key_handler;
    windows[window].panel_draw = panel_draw;
    windows[window].panel_handler = panel_handler;
    windows[window].unread_panel_number = unread_panel_number;
    windows[window].control_count = control_count;
    windows[window].focused_control = focused_control;
    windows[window].active_control = active_control;
    windows[window].page_flags = page_flags;
    windows[window].page_event = page_event;
    windows[window].page_x = page_x;
    windows[window].page_y = page_y;
    windows[window].page_width = page_width;
    windows[window].page_height = page_height;
    windows[window].ui_mode = (int)ui_mode;
    memcpy((int)(windows[window].controls), (int)&page_controls[0], 0x2f80);
    memcpy((int)(windows[window].page_data), (int)&kept_page_data, 0x32);
    memcpy((int)(windows[window].text), (int)&page_text, 0x251c);
    windows[window].toolbar_pictures = toolbar_pictures;
}
