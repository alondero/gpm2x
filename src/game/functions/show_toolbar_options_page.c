/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040e920.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset
#include "text.h"
#include "settings.h"

extern unsigned short kept_button_x[];
extern unsigned int page_choice_1;
extern unsigned char toolbar_choice_is_on[];
extern unsigned char text_buffer[];
extern int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned int app_instance;
extern unsigned char toolbar_old_style_choice;
extern unsigned int control_count;
extern unsigned int toolbar_first_control;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int draw_toolbar_options_page(void);
int list_toolbar_icons(void);
int toolbar_options_page_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_page(unsigned int flags);
int memset();

void show_toolbar_options_page(void)
{
    int i;
    unsigned int buffer [48];

    i = 0;
    toolbar_old_style_choice = settings.toolbar_is_old_style;
    for (; i < 10; i = i + 1) {
        kept_button_x[i * 2] = (unsigned short)(unsigned char)settings.icon_bar_icons[i];
    }
    list_toolbar_icons();
    control_pictures = page_button_pictures;
    load_file("cfghots.edy", control_pictures, 0x7bc0);
    open_page(draw_toolbar_options_page, toolbar_options_page_action, no_key_action);
    add_control(10, "", 500, 0x199, 0, 0x401b, 0, 3, 0);
    add_control(1, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0xb, "", 0x1ae, 0x199, 0, 0x72, 0, 5, 0);
    add_control(2, load_text(0x1d60), 300, 0x172, 4, 0x75, 0xb, 0, 0);
    add_control(3, load_text(0x1d61), 0x1ae, 0x172, 4, 100, 0xb, 0, 0);
    add_control(6, "", 0x1e, 0x172, 1, 0, 0, (((toolbar_old_style_choice == 0) ? -1 : 0) & 0xfffffffe) + 0x5b,
        0x8000);
    for (i = 0; i < 3; i = i + 1) {
        add_hotspot(4, i * 0xc3 + 0x4b, 0x42, 0x92, 0x118);
    }
    memset(buffer, 0, 0xc0);
    for (i = 0; i < 10; i = i + 1) {
        buffer[i] = 1;
    }
    toolbar_first_control = control_count;
    for (i = 0; i < 0x2a; i = i + 1) {
        add_control(5, "", (i / 0xe) * 0xc3 + 0x32, (i % 0xe) * 0x14 + 0x42, 1, 0, 0
            , (((toolbar_choice_is_on[i * 2] == 0) ? -1 : 0) & 0xfffffffe) + 0x5b, 0x8000);
    }
    page_choice_1 = 0;
    show_page(0);
}
