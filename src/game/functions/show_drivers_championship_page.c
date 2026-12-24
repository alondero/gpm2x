/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e9040.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern int page_choice_2;
extern int page_choice_3;
extern int control_pictures;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int add_icon_bar(void);
int championship_page_action(void);
int draw_drivers_championship_page(void);
int list_drivers_by_position(void);

void show_drivers_championship_page(void)
{
    load_file("general.edy", control_pictures, 0x3de0);
    if (page_context == 10) {
        load_file("continue.edy", control_pictures, 0x14a0);
    }
    page_choice_3 = list_drivers_by_position();
    page_choice_2 = 0;
    open_page(draw_drivers_championship_page, championship_page_action, no_key_action);
    add_control(2, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_control(2, "", 500, 0x199, 2, 0x4027, 0, 5, 0);
    add_control(2, "", 0x1ae, 0x199, 2, 0x4025, 0, 3, 0);
    dim_control(3, 0);
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
}
