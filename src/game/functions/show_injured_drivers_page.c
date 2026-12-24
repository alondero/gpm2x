/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041a990.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern int control_pictures;
extern char title_buffer[];
extern int page_button_pictures;
extern int main_window;
extern int app_instance;
extern int control_count;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int ignore_key(void);
int list_injured_drivers(void);
int draw_injured_drivers_page(void);
int injured_drivers_page_action(void);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int add_icon_bar(void);

void show_injured_drivers_page(void)
{

    control_pictures = page_button_pictures;
    load_file("general.edy", control_pictures, 0x7bc0);
    page_choice_1 = 0;
    page_choice_2 = list_injured_drivers();
    if (page_choice_2 == 0) {
        show_message(main_window, load_text(0xce), load_title(0x1922), 0x30);
    }
    else {
        open_page(draw_injured_drivers_page, injured_drivers_page_action, ignore_key);
        add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
        if (10 < page_choice_2) {
            add_control(1, "", 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
            add_control(2, "", 500, 0x199, 0, 0x4027, 0, 5, 0);
            dim_control(control_count - 2, 0);
        }
        add_icon_bar();
        show_page(0);
    }
}
