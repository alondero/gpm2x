/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040b0a0.

#include "network_state.h"
#include "settings.h"

extern short page_context;
extern short race_index;
extern char unread_main_page_number;
extern unsigned char test_is_under_way;
extern char secret_letters_typed;
extern int main_button_pictures;
extern int control_pictures;
extern unsigned char toolbar_menu_lines[];
extern int control_count;
int save_or_restore_area(int x, int y, int width, int height, unsigned char flags);
int draw_main_page();
int main_page_action(void);
int main_page_key(void);
int load_icon_bar();
int open_page(int draw, int handler, int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_menu_button_hotspot(int value, int x, int y, int width, int height, int key);
int show_page(int flags);
int disable_control(int control);
int add_icon_bar();
int count_human_teams(void);
int random_music(void);

void show_main_page(void)
{
    int i;

    i = 0;
    control_pictures = main_button_pictures;
    save_or_restore_area(0, 0, 0, 0, 4);
    if (network.mode != 0) {
        load_icon_bar();
    }
    unread_main_page_number = race_index & 7;
    secret_letters_typed = 0;
    random_music();
    test_is_under_way = 0;
    page_context = 0;
    open_page((void *)draw_main_page, (void *)main_page_action, (void *)main_page_key);
    for (; i < 9; i = i + 1) {
        if ((unsigned char)toolbar_menu_lines[i] > 1) {
            add_menu_button_hotspot(i, (int)settings.main_button_x[i],
                (int)settings.main_button_y[i], 0x3c, 0x2c, i + 0x31);
        }
        else {
            add_control(0, "", (int)settings.main_button_x[i],
                (int)settings.main_button_y[i], 0, i + 0x31, 0, i * 2 + 1, 0
                );
        }
    }
    i = 9;
    if (1 < (unsigned char)toolbar_menu_lines[i]) {
        add_menu_button_hotspot(0xfffffffe, (int)settings.main_button_x[i],
            (int)settings.main_button_y[i], 0x3c, 0x2c, 0x3d);
    }
    i = 10;
    if (1 < (unsigned char)toolbar_menu_lines[i]) {
        add_menu_button_hotspot(0xfffffffd, (int)settings.main_button_x[i],
            (int)settings.main_button_y[i], 0x3c, 0x2c, 0x2d);
    }
    else {
        add_control(0, "", (int)settings.main_button_x[10], (int)settings.main_button_y[10], 0, 0x2d, 0, 0xfffffffb, 0);
    }
    add_control(0, "", 10, 0x154, 0, 0x20, 0, 0xffffffff, 0);
    if (network.mode != 0) {
        disable_control(control_count - 1);
    }
    if (count_human_teams() == 1) {
        disable_control(control_count - 1);
    }
    add_icon_bar();
    show_page(0);
}
