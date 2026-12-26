/* Replaces src/game/functions/close_menu.c.
 *
 * Changed: closes the reactive HD dropdown menu state alongside restoring menu_area.
 */
#include "../hud_bridge.h"

extern short menu_area_left;
extern short menu_area_top;
extern short menu_area_right;
extern short menu_area_bottom;
extern char menus_are_on;
extern char menu_mode;
extern char ui_mode;
extern int pressed_key;
extern int menu_line_shown;
extern int menu_needs_redraw;
int restore_menu_area(void);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void close_menu(void)
{
    hud_dropdown_close(hud_main_window_handle());
    restore_menu_area();
    refresh_area((int)menu_area_left, (int)menu_area_top, (int)menu_area_right - (int)menu_area_left,
        (int)menu_area_bottom - (int)menu_area_top);
    menu_area_left = 0xffff;
    menu_area_right = 0xffff;
    menu_area_top = 0xffff;
    menu_area_bottom = 0xffff;
    ui_mode = menu_mode;
    menus_are_on = 1;
    menu_needs_redraw = 1;
    menu_line_shown = 9999;
    pressed_key = 0;
}
