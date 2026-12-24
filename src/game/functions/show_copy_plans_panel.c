/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045f220.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
#undef strcpy
#include "text.h"

extern short page_context;
extern int page_choice_2;
extern char text_buffer[];
extern int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int draw_copy_plans_panel(void);
int copy_plans_panel_action(void);
int strcat();
int strcpy();

void show_copy_plans_panel(void)
{
    int unused_3;
    int the_mode;
    char the_label[52];
    char label_4[52];
    char label_3[52];

    unused_3 = 0;
    the_mode = page_choice_2;
    strcpy(label_3, load_text(0x1af4));
    strcpy(label_4, load_text(0x1af4));
    strcpy(the_label, load_text(0x1af4));
    if (page_context == 6) {
        the_mode = 2;
    }
    switch (the_mode) {
    case 0:
        strcat(label_3, load_text(0x1af5));
        strcat(label_4, load_text(0x1af6));
        break;
    case 1:
        strcat(label_3, load_text(0x1af7));
        strcat(label_4, load_text(0x1af6));
        break;
    case 2:
        strcat(label_3, load_text(0x1af7));
        strcat(label_4, load_text(0x1af5));
        strcat(the_label, load_text(0x1af6));
        break;
    }
    open_panel(load_text(0x1af8), 0xe1, 0x100, 0, draw_copy_plans_panel, copy_plans_panel_action);
    add_panel_control(0, load_text(0x11de), 0, 0, 2, 99, 1, 0, 0x4100);
    add_panel_control(0, load_text(0x1af9), 0, 0x28, 5, 0x31, 0, 0, 0x200);
    add_panel_control(0, label_3, 0, 0x50, 5, 0x32, 0, 0, 0x200);
    add_panel_control(0, label_4, 0, 0x78, 5, 0x33, 0, 0, 0x200);
    if (page_context == 6) {
        add_panel_control(0, the_label, 0, 0xa0, 5, 0x34, 0, 0, 0x200);
    }
    show_panel(0);
}
