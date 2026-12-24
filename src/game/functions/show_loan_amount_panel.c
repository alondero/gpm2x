/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00474040.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"

extern int page_choice_1;
extern int panel_y;
extern unsigned char text_buffer[];
extern short player_team;
extern int panel_x;
extern int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, int place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(int flags);
int add_panel_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int draw_loan_amount_panel(void);
int loan_amount_panel_action(void);
int largest_loan(void);
int sprintf();

void show_loan_amount_panel(int choice)
{
    char this_text [80];

    page_choice_1 = choice;
    if (choice == 1) {
        open_panel(load_text(0x2430), 0x118, 0xb4, 2, (void *)draw_loan_amount_panel, (void *)loan_amount_panel_action);
    }
    else {
        open_panel(load_text(0x2430), 0x118, 0xaa, 2, (void *)draw_loan_amount_panel, (void *)loan_amount_panel_action);
    }
    panel_y = 0x82;
    panel_x = panel_y;
    if (choice == 1) {
        add_panel_control(0, load_text(0x12f0), 0, 0, 2, 0x6f, 1, 0, 0x4100);
        add_panel_control(0, load_text(0x225e), 0, 0, 3, 0x61, 1, 0, 0x5000);
    }
    else {
        add_panel_control(0, load_text(0x12f0), 0, 0, 2, 0x6f, 1, 0, 0x4100);
        add_panel_control(0, load_text(0x225f), 0, 0, 3, 0x6d, 1, 0, 0x5000);
    }
    if (choice == 1) {
        sprintf(this_text, "%ld", largest_loan());
        add_panel_text_field(0x55, 0x46, 0xaa, 0x58, 0, 8, this_text, 0);
    }
    else {
        sprintf(this_text, "%ld", teams[player_team].loan_remaining);
        add_panel_text_field(0x55, 0x46, 0xaa, 0x58, 0, 8, this_text, 0);
    }
    show_panel(0);
}
