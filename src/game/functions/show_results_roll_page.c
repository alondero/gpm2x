/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eae90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"

typedef int code();

extern char roll_row;
extern int roll_y;
extern short page_context;
extern int graphics_buffer;
extern int scratch_buffer;
extern int results_roll_step;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int start_page_timer(unsigned int callback, unsigned int rate);
int load_backdrop(char *name, unsigned int flags);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int add_icon_bar(void);
int fade_to_black(code *callback);
int draw_results_roll_page(void);
int results_roll_page_action(void);
int network_results_roll_step(void);
int results_roll_timer_step(void);

void show_results_roll_page(void)
{
    roll_row = 0;
    results_roll_step = 2;
    roll_y = 0x15e;
    if (network.mode != 0) {
        fade_to_black(no_key_action);
    }
    load_file("resulcar.edy", graphics_buffer, 62000);
    load_file("redbloks.edy", scratch_buffer, 0x6e9a);
    open_page(draw_results_roll_page, results_roll_page_action, no_key_action);
    add_control(2, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
    if (network.mode != 0) {
        start_page_timer(network_results_roll_step, 1);
        network_results_roll_step();
    }
    else {
        start_page_timer(results_roll_timer_step, 0xf);
    }
    if (network.mode != 0) {
        load_backdrop("dumgame.pcx", 0x104);
    }
}
