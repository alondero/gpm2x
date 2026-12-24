/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00473290.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "settings.h"

extern unsigned char text_buffer[];
extern unsigned int control_pictures;
extern int page_button_pictures;
extern int app_instance;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int add_icon_bar(void);
int draw_bank_loans_page(void);
int bank_loans_page_action(void);
int show_advice_panel(int advice);

void show_bank_loans_page(void)
{

    control_pictures = page_button_pictures;
    load_file("okadvice.edy", control_pictures, 0x2940);
    open_page(draw_bank_loans_page, bank_loans_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0x14, load_text(0x17c1), 0x9c, 0xf1, 3, 0x72, 1, 0, 0);
    add_control(0, load_text(0x17c2), 0x2b, 0xf1, 3, 0x62, 1, 0, 0);
    add_icon_bar();
    show_page(0);
    if ((settings.game_options & 8) != 0) {
        show_advice_panel(0x15);
    }
}
