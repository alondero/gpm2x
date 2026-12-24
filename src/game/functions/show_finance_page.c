/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00470860.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern int page_choice_1;
extern int control_pictures;
extern int page_button_pictures;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int add_icon_bar(void);
int draw_finance_page(void);
int finance_page_action(void);

void show_finance_page(void)
{
    page_choice_1 = 1;
    control_pictures = page_button_pictures;
    load_file("profit.edy", page_button_pictures, 0x3de0);
    open_page(draw_finance_page, finance_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
    add_control(0, "", 500, 0x199, 2, 0x401b, 0, 3, 0);
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
}
