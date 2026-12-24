/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052bd30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "network_state.h"
#include "control.h"
#include "car.h"
#include "team.h"

typedef int code();

extern short race_screen;
extern short race_team;
extern short race_view_on;
extern short shown_cars[];
extern short two_cars_view_on;
extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern int main_window;
extern int scratch_buffer;
extern int control_count;
extern int pit_stops_expected;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int palette_is_black(void);
int load_backdrop(char *name, unsigned int flags);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int find_control(int value);
int disable_control(int control);
int add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int start_race_clock(void);
int fade_to_black(code *callback);
int count_human_teams(void);
int stop_movie(int run_callback);
int close_windows(void);
int store_window(int window, unsigned int handle);
HCURSOR set_cursor(LPCSTR cursor_id);
int refresh_race_pages(void);
unsigned int car_is_running(int car);
int choose_race_drivers(void);
int draw_two_cars_page(void);
int weather_button_picture(void);
int two_cars_page_action(void);
int sprintf();

void show_two_cars_page(void)
{
    unsigned int icons[9] = {7, 0x19, 0x1b, 0x31, 0x2d, 0x1d, 0x2b, 0x2f, 0};
    int the_xpos;
    int i;
    int stop_index;
    char this_text[12];
    int this_consty;

    choose_race_drivers();
    pit_stops_expected = 0;
    for (i = 0; i < 3; i = i + 1) {
        player_team = race_team;
        shown_cars[i] =
            (short)teams[player_team].race_driver[i];
    }
    if (*(short *)((char *)&shown_cars + 0x2) == -1) {
        *(short *)((char *)&shown_cars + 0x2) = *(short *)((char *)&shown_cars + 0x4);
        *(short *)((char *)&shown_cars + 0x4) = -1;
    }
    close_windows();
    if (palette_is_black() != 0) {
        fade_to_black((void *)no_key_action);
        load_backdrop("dumgame.pcx", 0x104);
    }
    stop_movie(0);
    control_pictures = page_button_pictures;
    load_file("studbutt.edy", control_pictures, 0x2940);
    load_file("lrgslide.edy", scratch_buffer + 25000, 300);
    race_screen = 7;
    open_page((void *)draw_two_cars_page, (void *)two_cars_page_action, (void *)no_key_action);
    add_control(1, "", 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
    add_control(2, "", 500, 0x199, 2, 0x400d, 0, 3, 0);
    if ((network.mode != 0) && (network.player != 0)) {
        disable_control(control_count - 1);
    }
    this_consty = 0x177;
    for (i = 0; i < 2; i = i + 1) {
        if (i == 0) {
            the_xpos = 0xf6;
        }
        else {
            the_xpos = 0x1b9;
        }
        the_xpos = the_xpos + 0x1e;
        add_control(i + 10, "", the_xpos, this_consty, 1, 0, 0, 1, 0x11);
        the_xpos = the_xpos + 0x1e;
        add_control(i + 0xc, "", the_xpos, this_consty, 1, 0, 0, 3, 0x11);
        the_xpos = the_xpos + 0x1e;
        add_control(i + 0xe, "", the_xpos, this_consty, 1, i + 0x31, 0, 0x1f, 0x11);
        the_xpos = the_xpos + 0x1e;
        add_control(i + 0x10, "", the_xpos, this_consty, 1, i + 0x31, 0, 0x21, 0x11);
        the_xpos = the_xpos + 0x1e;
        add_control(i + 0x12, "", the_xpos, this_consty, 1, i + 0x31, 0, 0x23, 0x11);
    }
    this_consty = 0x164;
    for (i = 0; i < 2; i = i + 1) {
        if (shown_cars[i] != -1) {
            if (i == 0) {
                the_xpos = 0x11e;
            }
            else {
                the_xpos = 0x1e2;
            }
            for (stop_index = 0; stop_index < 4; stop_index = stop_index + 1) {
                sprintf(this_text, "%d",
                    (unsigned int)cars[shown_cars[i]].pit_lap[stop_index]);
                add_text_field(the_xpos, this_consty, the_xpos + 0x19, this_consty + 0x10, this_consty, 2, this_text, 0x580);
                page_controls[control_count - 1].value = i * 5 + stop_index + 0x28;
                if ((car_is_running((int)shown_cars[i]) == 0) ||
                    (cars[shown_cars[i]].pit_lap[stop_index] == 0xff)) {
                    disable_control(control_count - 1);
                }
                the_xpos = the_xpos + 0x27;
            }
            if (i == 0) {
                the_xpos = 0x11e;
            }
            else {
                the_xpos = 0x1e2;
            }
            for (stop_index = 0; stop_index < 4; stop_index = stop_index + 1) {
                add_hotspot(i * 5 + stop_index + 0x32, the_xpos, this_consty, 0x14, 0x10);
                page_controls[control_count - 1].refresh_right = the_xpos + 0x14;
                if ((car_is_running((int)shown_cars[i]) == 0) ||
                    (cars[shown_cars[i]].pit_lap[stop_index] != 0xff)) {
                    disable_control(control_count - 1);
                }
                the_xpos = the_xpos + 0x27;
            }
        }
    }
    this_consty = 0x19c;
    the_xpos = 0xd5;
    icons[7] = weather_button_picture();
    for (i = 0; i < 8; i = i + 1) {
        the_xpos = the_xpos + 0x1e;
        add_control(i + 0x1e, "", the_xpos, this_consty, 1, 0, 0, icons[i], 0x11);
    }
    if ((network.mode != 0) || (count_human_teams() == 0)) {
        disable_control(find_control(0x1e));
    }
LAB_0052c2f7:
    this_consty = 0x146;
    for (i = 0; i < 2; i = i + 1) {
        if (shown_cars[i] != -1) {
            the_xpos = ((unsigned int)i < 1 ? 252 : 450) - 1;
            add_press_hotspot(i + 0x3c, the_xpos, this_consty, 0x32, 0x1e);
            add_press_hotspot(i + 0x3e, the_xpos + 0x3c, this_consty, 0x32, 0x1e);
            add_press_hotspot(i + 0x40, the_xpos + 0x78, this_consty, 0x32, 0x1e);
        }
    }
    add_hotspot(5, 0x115, 0x25, 0x140, 200);
    race_view_on = 0;
    two_cars_view_on = 1;
    show_page(0);
    store_window(0, main_window);
    set_cursor(0x7f00);
    refresh_race_pages();
    start_race_clock();
}
