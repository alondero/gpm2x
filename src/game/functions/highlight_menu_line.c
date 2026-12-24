/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040ae50.

#include "popup.h"

extern unsigned int menu_line_shown;
int swap_menu_colours(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void highlight_menu_line(int line)
{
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
