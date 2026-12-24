/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004421c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char chosen_circuit;
extern unsigned char chosen_country;
extern unsigned int page_choice_1;
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int draw_choose_circuit_page(void);
int choose_circuit_page_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_page(unsigned int flags);

void show_choose_circuit_page(void)
{
    int i;

    i = 0;
    control_pictures = page_button_pictures + 0x400;
    load_file("contcanc.edy", control_pictures, 0x2940);
    chosen_circuit = teams[page_choice_1].home_circuit;
    chosen_country = teams[page_choice_1].home_country;
    open_page(draw_choose_circuit_page, choose_circuit_page_action, no_key_action);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, "", 500, 0x199, 0, 0x401b, 0, 3, 0);
    for (; i < 0x14; i = i + 1) {
        add_hotspot(0, (i % 5) * 0x51 + 0x19, (i / 5 & 3U) * 100 + 0x2a, 0x4e, 0x69);
    }
    show_page(0);
}
