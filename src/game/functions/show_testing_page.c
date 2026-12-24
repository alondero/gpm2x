/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f9f40.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"

extern char text_buffer[];
extern short player_team;
extern unsigned int app_instance;
extern int control_count;
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int testing_page_key(void);
int draw_testing_page(void);
int testing_page_action(void);
int sprintf();

void show_testing_page(void)
{

    char text [20];

    open_page(draw_testing_page, testing_page_action, testing_page_key);
    add_control(0, "", 0x23a, 0xd1, 0, 0x69, 0, 7, 0);
    add_control(0, "", 0x23a, 0x103, 0, 0x65, 0, 9, 0);
    add_control(0, "", 0x23a, 0x135, 0, 0x61, 0, 0xb, 0);
    add_control(0, "", 0x23a, 0x167, 0, 99, 0, 0x11, 0);
    disable_control(control_count - 2);
    disable_control(control_count - 3);
    disable_control(control_count - 4);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, "", 500, 0x199, 0, 0x72, 0, 5, 0);
    add_control(0, "", 0x1ae, 0x199, 0, 0x73, 0, 0x13, 0);
    add_control(0, load_text(0x1c93), 0x113, 0x90, 2, 100, 1, 0, 0);
    sprintf(text, "%d", (unsigned int)teams[player_team].test_laps);
    add_text_field(0x83, 100, 0xab, 0x78, 0, 3, text, 0);
    add_control(0, "", 0xc0, 100, 2, 0, 0, 0, 8);
    add_control(0, "", 0xac, 100, 2, 0, 0, 0, 0x10);
    add_control(0, "", 0x82, 0x80, 2, 0, 0, 0, 0x20);
    add_control(0, "", 0x82, 0x96, 2, 0, 0, 0, 0x20);
    show_page(0);
}
