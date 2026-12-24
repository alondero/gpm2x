/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040ac00.

#include "popup.h"

extern int mouse_x;
extern int mouse_y;
extern char submenu_is_open;
extern int submenu_line_value;
extern int submenu_parent_line;
extern char mouse_is_in_submenu;
extern int mouse_is_inside();

int menu_line_at_mouse(void)
{
    int the_old_mouse_x;
    int the_old_mouse_y;
    int i;

    the_old_mouse_x = mouse_x;
    the_old_mouse_y = mouse_y;
    for (i = 0; i < 0xf; i++) {
        if (menu_lines[i].left == 0 && menu_lines[i].top == 0) {
            return 0x270f;
        }
        if ((char)mouse_is_inside(menu_lines[i].left, menu_lines[i].top, menu_lines[i].right, menu_lines[i].bottom) == 1) {
            mouse_is_in_submenu = 0;
            if (submenu_is_open == 1 && submenu_parent_line < i) {
                mouse_is_in_submenu = 1;
                submenu_line_value = menu_lines[i].submenu_value;
                return 7;
            }
            else {
                return i;
            }
        }
    }
    return 0x270f;
}
