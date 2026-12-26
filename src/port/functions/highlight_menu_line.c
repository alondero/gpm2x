/* Replaces src/game/functions/highlight_menu_line.c.
 *
 * Changed: when OPTION_MODERN_HUD is enabled, highlights the row in the reactive HD
 * dropdown menu instead of swapping palette pixels in the framebuffer.
 */
#include "popup.h"
#include "../hud_bridge.h"

extern unsigned int menu_line_shown;
int swap_menu_colours(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void highlight_menu_line(int line)
{
    if (option(OPTION_MODERN_HUD)) {
        if (menu_line_shown != (unsigned int)line) {
            menu_line_shown = line;
            hud_dropdown_set_highlight(hud_main_window_handle(), (line >= 0 && line < 0xf) ? line : -1);
            view_repaint(hud_main_window_handle());
        }
        return;
    }
    if ((line != 9999) && (menu_line_shown != line)) {
        if (menu_line_shown != 9999) {
            swap_menu_colours(menu_lines[menu_line_shown].left + 1,
                menu_lines[menu_line_shown].top,
                menu_lines[menu_line_shown].right - 1,
                menu_lines[menu_line_shown].bottom);
            refresh_area(menu_lines[menu_line_shown].left + 1,
                menu_lines[menu_line_shown].top,
                menu_lines[menu_line_shown].right - 1,
                menu_lines[menu_line_shown].bottom);
        }
        if (line < 0xf) {
            menu_line_shown = line;
            swap_menu_colours(menu_lines[line].left + 1,
                menu_lines[line].top,
                menu_lines[line].right - 1,
                menu_lines[line].bottom);
            refresh_area(menu_lines[line].left + 1,
                menu_lines[line].top,
                menu_lines[line].right - 1,
                menu_lines[line].bottom);
        }
    }
}
