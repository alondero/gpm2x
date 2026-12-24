/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00451710.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern int page_choice_2;
extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int add_icon_bar(void);
int draw_engine_contract_page(void);
int engine_contract_page_action(void);
int show_advice_panel(int advice);

void show_engine_contract_page(void)
{
    control_pictures = page_button_pictures;
    load_file("engine.edy", page_button_pictures + 0x14a0, 0x2940);
    page_choice_2 = (int)player_team;
    if (page_context == 10) {
        open_page(draw_engine_contract_page, engine_contract_page_action, no_key_action);
    }
    else {
        open_page(draw_engine_contract_page, engine_contract_page_action, ignore_key);
    }
    add_control(0, "", 500, 0x199, 0, 0x6c, 0, 3, 0);
    add_control(0, "", 0x23a, 0x167, 0, 0x6f, 0, 5, 0);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
    show_advice_panel(0x1e);
}
