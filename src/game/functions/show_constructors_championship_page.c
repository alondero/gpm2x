/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e9750.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern int graphics_buffer;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int add_icon_bar(void);
int championship_page_action(void);
int draw_constructors_championship_page(void);

void show_constructors_championship_page(void)
{
    load_file("resulcar.edy", graphics_buffer, 0xd4f8);
    open_page(draw_constructors_championship_page, championship_page_action, no_key_action);
    add_control(2, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
}
