/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00481810.

#include "network_state.h"
#include "control.h"

extern unsigned char race_button_set;
extern unsigned char session_type;
extern unsigned int main_window;
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int find_control(int value);
int disable_control(int control);
int enable_control(int control, int redraw);
int draw_race_buttons(unsigned int unused_button, int redraw);
int restore_area(int x, int y, int width, int height);
int store_window(int window, unsigned int handle);

void set_race_buttons(int redraw)
{
    int race_numbers[3][5];
    int j;
    int race_icons[3][5];
    int the_race_is_text[3][5];
    int the_practice_pictures_table[3][5];
    int link_race_state[3][5];
    int link_practice_icons[3][5];
    int practice_numbers[3][5];
    int the_link_racing_values[3][5];
    int the_network_race_pictures[3][5];
    int link_practice_state_table_4[3][5];
    int next_button;
    int practice_state[3][5];
    int link_session_values[3][5];

    race_numbers[0][0] = 0x29;
    race_numbers[0][1] = 0x2a;
    race_numbers[0][2] = 0x2c;
    race_numbers[0][3] = 0x30;
    race_numbers[0][4] = 0x2b;
    race_numbers[1][0] = 0x2f;
    race_numbers[1][1] = 0x2d;
    race_numbers[1][2] = 0x2e;
    race_numbers[1][3] = 10;
    race_numbers[1][4] = 0xc;
    race_numbers[2][0] = 0x1a;
    race_numbers[2][1] = 0x10;
    race_numbers[2][2] = 0x23;
    race_numbers[2][3] = 0xb;
    race_numbers[2][4] = 0x1b;
    race_icons[0][0] = 0x1b;
    race_icons[0][1] = 0x19;
    race_icons[0][2] = 0x1d;
    race_icons[0][3] = 0x31;
    race_icons[0][4] = 0x2d;
    race_icons[1][0] = 0x23;
    race_icons[1][1] = 0x1f;
    race_icons[1][2] = 0x21;
    race_icons[1][3] = 0;
    race_icons[1][4] = 0;
    race_icons[2][0] = 0x13;
    race_icons[2][1] = 0x11;
    race_icons[2][2] = 0x2b;
    race_icons[2][3] = 0;
    race_icons[2][4] = 0x2f;
    the_race_is_text[0][0] = 0;
    the_race_is_text[0][1] = 0;
    the_race_is_text[0][2] = 0;
    the_race_is_text[0][3] = 0;
    the_race_is_text[0][4] = 0;
    the_race_is_text[1][0] = 0;
    the_race_is_text[1][1] = 0;
    the_race_is_text[1][2] = 0;
    the_race_is_text[1][3] = 1;
    the_race_is_text[1][4] = 1;
    the_race_is_text[2][0] = 0;
    the_race_is_text[2][1] = 1;
    the_race_is_text[2][2] = 0;
    the_race_is_text[2][3] = 1;
    the_race_is_text[2][4] = 1;
    practice_numbers[0][0] = 0x2c;
    practice_numbers[0][1] = 0x21;
    practice_numbers[0][2] = 0;
    practice_numbers[0][3] = 0;
    practice_numbers[0][4] = 0;
    practice_numbers[1][0] = 0x2f;
    practice_numbers[1][1] = 10;
    practice_numbers[1][2] = 0xc;
    practice_numbers[1][3] = 0;
    practice_numbers[1][4] = 0;
    practice_numbers[2][0] = 0x10;
    practice_numbers[2][1] = 0xb;
    practice_numbers[2][2] = 0x1b;
    practice_numbers[2][3] = 0;
    practice_numbers[2][4] = 0;
    practice_state[0][0] = 0;
    practice_state[0][1] = 0;
    practice_state[0][2] = 2;
    practice_state[0][3] = 2;
    practice_state[0][4] = 2;
    practice_state[1][0] = 0;
    practice_state[1][1] = 1;
    practice_state[1][2] = 1;
    practice_state[1][3] = 2;
    practice_state[1][4] = 2;
    practice_state[2][0] = 1;
    practice_state[2][1] = 1;
    practice_state[2][2] = 1;
    practice_state[2][3] = 2;
    practice_state[2][4] = 2;
    the_practice_pictures_table[0][0] = 0x1d;
    the_practice_pictures_table[0][1] = 0x17;
    the_practice_pictures_table[0][2] = 0;
    the_practice_pictures_table[0][3] = 0;
    the_practice_pictures_table[0][4] = 0;
    the_practice_pictures_table[1][0] = 0x23;
    the_practice_pictures_table[1][1] = 0;
    the_practice_pictures_table[1][2] = 0;
    the_practice_pictures_table[1][3] = 0;
    the_practice_pictures_table[1][4] = 0;
    the_practice_pictures_table[2][0] = 0;
    the_practice_pictures_table[2][1] = 0;
    the_practice_pictures_table[2][2] = 0x2f;
    the_practice_pictures_table[2][3] = 0;
    the_practice_pictures_table[2][4] = 0;
    the_link_racing_values[0][0] = 0x29;
    the_link_racing_values[0][1] = 0x2a;
    the_link_racing_values[0][2] = 0x2c;
    the_link_racing_values[0][3] = 0x30;
    the_link_racing_values[0][4] = 0x2b;
    the_link_racing_values[1][0] = 0x2f;
    the_link_racing_values[1][1] = 0x2d;
    the_link_racing_values[1][2] = 0x2e;
    the_link_racing_values[1][3] = 0;
    the_link_racing_values[1][4] = 0;
    the_link_racing_values[2][0] = 0x1a;
    the_link_racing_values[2][1] = 0x10;
    the_link_racing_values[2][2] = 0x23;
    the_link_racing_values[2][3] = 0x1b;
    the_link_racing_values[2][4] = 0;
    the_network_race_pictures[0][0] = 0x1b;
    the_network_race_pictures[0][1] = 0x19;
    the_network_race_pictures[0][2] = 0x1d;
    the_network_race_pictures[0][3] = 0x31;
    the_network_race_pictures[0][4] = 0x2d;
    the_network_race_pictures[1][0] = 0x23;
    the_network_race_pictures[1][1] = 0x1f;
    the_network_race_pictures[1][2] = 0x21;
    the_network_race_pictures[1][3] = 0;
    the_network_race_pictures[1][4] = 0;
    the_network_race_pictures[2][0] = 0x13;
    the_network_race_pictures[2][1] = 0x11;
    the_network_race_pictures[2][2] = 0x2b;
    the_network_race_pictures[2][3] = 0x2f;
    the_network_race_pictures[2][4] = 0;
    link_race_state[0][0] = 0;
    link_race_state[0][1] = 0;
    link_race_state[0][2] = 0;
    link_race_state[0][3] = 0;
    link_race_state[0][4] = 0;
    link_race_state[1][0] = 0;
    link_race_state[1][1] = 0;
    link_race_state[1][2] = 0;
    link_race_state[1][3] = 2;
    link_race_state[1][4] = 2;
    link_race_state[2][0] = 0;
    link_race_state[2][1] = 1;
    link_race_state[2][2] = 0;
    link_race_state[2][3] = 1;
    link_race_state[2][4] = 2;
    link_session_values[0][0] = 0x2c;
    link_session_values[0][1] = 0x21;
    link_session_values[0][2] = 0x2f;
    link_session_values[0][3] = 0x10;
    link_session_values[0][4] = 0x1b;
    link_session_values[1][0] = 0x2f;
    link_session_values[1][1] = 0;
    link_session_values[1][2] = 0;
    link_session_values[1][3] = 0;
    link_session_values[1][4] = 0;
    link_session_values[2][0] = 0x10;
    link_session_values[2][1] = 0x1b;
    link_session_values[2][2] = 0;
    link_session_values[2][3] = 0;
    link_session_values[2][4] = 0;
    link_practice_icons[0][0] = 0x1d;
    link_practice_icons[0][1] = 0x17;
    link_practice_icons[0][2] = 0x23;
    link_practice_icons[0][3] = 0;
    link_practice_icons[0][4] = 0;
    link_practice_icons[1][0] = 0x23;
    link_practice_icons[1][1] = 0;
    link_practice_icons[1][2] = 0;
    link_practice_icons[1][3] = 0;
    link_practice_icons[1][4] = 0;
    link_practice_icons[2][0] = 0;
    link_practice_icons[2][1] = 0;
    link_practice_icons[2][2] = 0;
    link_practice_icons[2][3] = 0;
    link_practice_icons[2][4] = 0;
    link_practice_state_table_4[0][0] = 0;
    link_practice_state_table_4[0][1] = 0;
    link_practice_state_table_4[0][2] = 0;
    link_practice_state_table_4[0][3] = 1;
    link_practice_state_table_4[0][4] = 1;
    link_practice_state_table_4[1][0] = 0;
    link_practice_state_table_4[1][1] = 2;
    link_practice_state_table_4[1][2] = 2;
    link_practice_state_table_4[1][3] = 2;
    link_practice_state_table_4[1][4] = 2;
    link_practice_state_table_4[2][0] = 1;
    link_practice_state_table_4[2][1] = 1;
    link_practice_state_table_4[2][2] = 2;
    link_practice_state_table_4[2][3] = 2;
    link_practice_state_table_4[2][4] = 2;
    next_button = find_control(0x46) + 1;
    if (redraw != 0) {
        restore_area(page_controls[next_button].left,
            page_controls[next_button].top, 0x96, 0x1c);
    }
    if (network.mode != 0) {
        if (session_type == 5) {
            for (j = 0; j < 5; j = j + 1, next_button = next_button + 1) {
                if (link_race_state[(unsigned int)race_button_set][j] != 0) {
                    page_controls[next_button].type = 4;
                }
                else {
                    page_controls[next_button].type = 0x11;
                    page_controls[next_button].picture =
                        the_network_race_pictures[(unsigned int)race_button_set][j];
                    page_controls[next_button].pressed_picture =
                        page_controls[next_button].picture - 1;
                }
                page_controls[next_button].value =
                    the_link_racing_values[(unsigned int)race_button_set][j];
                enable_control(next_button, redraw);
            }
        }
        else {
            for (j = 0; j < 5; j = j + 1, next_button = next_button + 1) {
                page_controls[next_button].value =
                    link_session_values[(unsigned int)race_button_set][j];
                if (link_practice_state_table_4[(unsigned int)race_button_set][j] == 2) {
                    disable_control(next_button);
                }
                else {
                    if (link_practice_state_table_4[(unsigned int)race_button_set][j] != 0) {
                        page_controls[next_button].type = 4;
                    }
                    else {
                        page_controls[next_button].type = 0x11;
                        page_controls[next_button].picture =
                            link_practice_icons[(unsigned int)race_button_set][j];
                        page_controls[next_button].pressed_picture =
                            page_controls[next_button].picture - 1;
                    }
                    enable_control(next_button, redraw);
                }
            }
        }
        if (session_type != 5) {
            next_button = find_control(0x46);
            disable_control(next_button);
        }
    }
    else {
        if (session_type == 5) {
            for (j = 0; j < 5; j = j + 1, next_button = next_button + 1) {
                if (the_race_is_text[(unsigned int)race_button_set][j] != 0) {
                    page_controls[next_button].type = 4;
                }
                else {
                    page_controls[next_button].type = 0x11;
                    page_controls[next_button].picture =
                        race_icons[(unsigned int)race_button_set][j];
                    page_controls[next_button].pressed_picture =
                        page_controls[next_button].picture - 1;
                }
                page_controls[next_button].value =
                    race_numbers[(unsigned int)race_button_set][j];
                enable_control(next_button, redraw);
            }
        }
        else {
            for (j = 0; j < 5; j = j + 1, next_button = next_button + 1) {
                page_controls[next_button].value =
                    practice_numbers[(unsigned int)race_button_set][j];
                if (practice_state[(unsigned int)race_button_set][j] == 2) {
                    disable_control(next_button);
                }
                else {
                    if (practice_state[(unsigned int)race_button_set][j] != 0) {
                        page_controls[next_button].type = 4;
                    }
                    else {
                        page_controls[next_button].type = 0x11;
                        page_controls[next_button].picture =
                            the_practice_pictures_table[(unsigned int)race_button_set][j];
                        page_controls[next_button].pressed_picture =
                            page_controls[next_button].picture - 1;
                    }
                    enable_control(next_button, redraw);
                }
            }
        }
    }
    if (redraw != 0) {
        draw_race_buttons(0, redraw);
        next_button = find_control(0x46) + 1;
        show_area(page_controls[next_button].left,
            page_controls[next_button].top, 0x96, 0x1c);
    }
    store_window(0, main_window);
}
