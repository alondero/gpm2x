/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040ad20.

extern char open_menu_number;
extern int highlighted_line;
unsigned int menu_title_at_mouse(void);
int open_menu(char menu);
int menu_line_at_mouse(void);
int restore_menu_area(void);
int highlight_menu_line(int line);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void menu_mouse_move(void)
{
    int menu;

    highlighted_line = menu_line_at_mouse();
    highlight_menu_line(highlighted_line);
    if (highlighted_line == 9999) {
        menu = menu_title_at_mouse();
        if ((menu != 0) && (open_menu_number != menu)) {
            restore_menu_area();
            refresh_area(0, 0x14, 0x280, 0x10e);
            open_menu(menu);
        }
    }
}
