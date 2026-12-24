/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ea7b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern unsigned int page_choice_1;
extern unsigned char season_number;
extern int control_pictures;
extern int page_button_pictures;
extern int control_count;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int add_icon_bar(void);
int draw_past_winners_page(void);
int past_winners_page_action(void);

void show_past_winners_page(void)
{
    control_pictures = page_button_pictures;
    load_file("records.edy", control_pictures + 0x3de0, 0x14a0);
    page_choice_1 = 0;
    open_page(draw_past_winners_page, past_winners_page_action, no_key_action);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, "", 0x23a, 0x167, 0, 0x72, 0, 7, 0);
    if (season_number >= 0x10) {
        add_control(0, "", 500, 0x199, 0, 0x4027, 0, 5, 0);
        add_control(0, "", 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
        dim_control(control_count - 1, 0);
    }
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
}
