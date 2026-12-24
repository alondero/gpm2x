/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e9f30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern int page_choice_1;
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
int list_drivers_by_position(void);
int draw_drivers_points_page(void);
int drivers_points_page_action(void);

void show_drivers_points_page(void)
{
    page_choice_3 = list_drivers_by_position();
    page_choice_1 = 0;
    page_choice_2 = 0;
    load_file("general.edy", control_pictures, 0xce40);
    load_file("ptspos.edy", control_pictures + 0x7bc0, 0x2940);
    open_page(draw_drivers_points_page, drivers_points_page_action, no_key_action);
    add_control(2, "", 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
    add_control(2, "", 0x168, 0x199, 2, 0x70, 0, 0xd, 0);
    add_control(2, "", 500, 0x199, 2, 0x4027, 0, 5, 0);
    add_control(2, "", 0x1ae, 0x199, 2, 0x4025, 0, 3, 0);
    dim_control(4, 0);
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
}
