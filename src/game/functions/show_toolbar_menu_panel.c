/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044a170.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"

extern unsigned short menu_top;
extern unsigned int menu_chosen_call;
extern unsigned int toolbar_menu_was_pressed;
extern unsigned int panel_flags;
extern unsigned int panel_x;
extern unsigned char menu_row;
extern unsigned char text_buffer[];
extern unsigned int toolbar_menu_first_picture;
extern int toolbar_menu_width;
extern unsigned char toolbar_menu_was_entered;
extern unsigned int toolbar_menu_control;
extern unsigned char drop_down_menu;
extern unsigned short menu_left;
extern unsigned char drop_down_is_from_icon;
extern int toolbar_menu_strings[];
extern unsigned int panel_y;
extern unsigned int panel_control;
extern unsigned char toolbar_menu_lines[];
extern unsigned int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_hotspot_key(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int key);
int show_panel(unsigned char flags);
int add_panel_drag_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int text_width(int text, unsigned int font);
int draw_toolbar_menu_panel(void);
int toolbar_menu_panel_action(void);
int draw_toolbar_button(int control, unsigned char flags);

void show_toolbar_menu_panel(int control, unsigned char menu, unsigned int chosen_call)
{
    int i;
    int unread_a;
    int y;
    int unread_8;
    int left_8;
    int right_9;
    int height;
    int line_width;

    i = 0;
    left_8 = page_controls[control].left;
    y = page_controls[control].top;
    right_9 = page_controls[control].right;
    toolbar_menu_control = control;
    draw_toolbar_button(toolbar_menu_control, 0x42);
    toolbar_menu_width = 0x50;
    for (; i < (int)(unsigned int)(unsigned char)toolbar_menu_lines[menu]; i = i + 1) {
        line_width = text_width(load_text(toolbar_menu_strings[(unsigned int)menu] + i), 0) + 0x20;
        if (toolbar_menu_width < line_width) {
            toolbar_menu_width = line_width;
        }
    }
    toolbar_menu_first_picture = 0;
    for (i = 0; i < (int)(unsigned int)menu; i = i + 1) {
        toolbar_menu_first_picture = toolbar_menu_first_picture + (unsigned int)(unsigned char)toolbar_menu_lines[i] * 2;
    }
    if (toolbar_menu_width + left_8 > 0x27e) {
        left_8 = right_9 - toolbar_menu_width;
    }
    if (left_8 < 0) {
        left_8 = 0;
    }
    height = (unsigned int)(unsigned char)toolbar_menu_lines[menu] * 0x10;
    if (0x1cb < page_controls[control].bottom + height) {
        y = page_controls[control].top - height;
    }
    else {
        y = page_controls[control].bottom;
    }
    if (y < 0x15) {
        y = 0x15;
    }
    unread_8 = toolbar_menu_width;
    drop_down_is_from_icon = 0;
    toolbar_menu_was_pressed = 0;
    drop_down_menu = menu;
    menu_row = 0xff;
    unread_a = toolbar_menu_strings[(unsigned int)menu];
    toolbar_menu_was_entered = 0;
    menu_chosen_call = chosen_call;
    open_panel("", 0, 0, 1, (void *)draw_toolbar_menu_panel, (void *)toolbar_menu_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_flags = panel_flags | 4;
    panel_x = 0;
    panel_y = 0;
    menu_left = (unsigned short)left_8;
    menu_top = (unsigned short)y;
    for (i = 0; i < (int)(unsigned int)(unsigned char)toolbar_menu_lines[menu]; i = i + 1)
    {
        add_panel_drag_hotspot(i, menu_left, y, toolbar_menu_width, 0x10);
        y = y + 0x10;
    }
    add_panel_drag_hotspot(0xffffffff, 0, 0, 0x280, 0x1cc);
    add_panel_hotspot_key(0x15, 0, 0, 1, 1, 0x4026);
    add_panel_hotspot_key(0x16, 0, 0, 1, 1, 0x4028);
    add_panel_hotspot_key(0x17, 0, 0, 1, 1, 0x400d);
    add_panel_hotspot_key(0x17, 0, 0, 1, 1, 0x4020);
    add_panel_hotspot_key(0x18, 0, 0, 1, 1, 0x401b);
    show_panel(0);
    panel_control = (unsigned int)(unsigned char)toolbar_menu_lines[menu];
}
