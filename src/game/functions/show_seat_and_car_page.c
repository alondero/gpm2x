/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004695a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern int seat_page_drivers[];
extern int page_choice_1;
extern char text_buffer[];
extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern int graphics_buffer;
extern int app_instance;
extern int scratch_buffer;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int ignore_key(void);
unsigned int helmet_number(int driver);
int find_driver(unsigned int team, unsigned int seat);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page_busy(unsigned int flags);
int disable_control(int control);
int add_icon_bar(void);
int draw_seat_and_car_page(void);
int seat_and_car_page_action(void);

void show_seat_and_car_page(void)
{
    int this_graphics;
    int the_index;
    int result_2;

    control_pictures = page_button_pictures;
    page_choice_1 = (int)player_team;
    load_file("general.edy", page_button_pictures, 0x14a0);
    load_file("chasbutt.edy", page_button_pictures + 0x14a0, 0x2940);
    load_file("colflags.edy", graphics_buffer + 15000, 0x1b80);
    open_page(draw_seat_and_car_page, seat_and_car_page_action, ignore_key);
    add_control(2, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_control(2, "", 0x23a, 0x167, 2, 0x400d, 1, 5, 0);
    add_control(2, load_text(0x1bfb), 6, 0x1a3, 2, 0x31, 0, 0, 0);
    add_control(2, load_text(0x1bfb), 200, 0x1a3, 2, 0x32, 0, 0, 0);
    add_control(2, load_text(0x1bfb), 0x1a4, 0x1a3, 2, 0x33, 0, 0, 0);
    add_control(2, load_text(0x3ae0), 6, 0x182, 2, 0x71, 0, 0, 0);
    add_control(2, load_text(0x3ae0), 200, 0x182, 2, 0x77, 0, 0, 0);
    add_control(2, load_text(0x3ae0), 0x1a4, 0x182, 2, 0x65, 0, 0, 0);
    this_graphics = graphics_buffer;
    for (the_index = 0; the_index < 3; the_index = the_index + 1) {
        load_file_block("redbloks.edy", the_index * 0x441 + scratch_buffer, 0x441,
            teams[player_team].car_number[the_index]);
        result_2 = find_driver((int)player_team, the_index);
        if (result_2 != 0) {
            result_2 = result_2 - 1;
            seat_page_drivers[the_index] = result_2;
            load_file_block("helm1.edy", this_graphics, 0x1000, helmet_number(result_2));
            this_graphics = this_graphics + 0x1000;
        }
        else {
            disable_control(the_index + 3);
            disable_control(the_index + 6);
        }
    }
    load_file_block("redbloks.edy", scratch_buffer + 0x882, 0x441, 0x1c);
    add_icon_bar();
    show_page_busy(0);
}
