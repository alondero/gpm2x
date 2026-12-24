/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00409cf0.

#include "control.h"

extern unsigned char menus_are_on;
extern unsigned char menu_mode;
extern char ui_mode;
extern char open_menu_number;
extern int menu_line_shown;
extern int highlighted_line;
unsigned int menu_title_at_mouse(void);
int draw_open_menu(void);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int hide_control_label(void);

void open_menu(char menu)
{
    if (!(((ui_mode == 11) || (ui_mode == 2)) && ((page_controls[0].flags & 1) != 1))) {
    }
    else {
        menus_are_on = 0;
        hide_control_label();
        if (menu == 0) {
            open_menu_number = menu_title_at_mouse();
        }
        else {
            open_menu_number = menu;
        }
        if (open_menu_number == 0) {
        }
        else {
            menu_line_shown = 9999;
            highlighted_line = 9999;
            if (ui_mode != 2) {
                menu_mode = ui_mode;
            }
            ui_mode = 2;
            draw_open_menu();
            refresh_area(0, 0x14, 0x280, 0xdc);
        }
    }
}
