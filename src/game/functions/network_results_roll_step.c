/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eb040.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "text.h"
#include "result.h"
#include "team.h"

extern unsigned char roll_row;
extern unsigned char last_grand_prix;
extern int roll_y;
extern unsigned char roll_length;
extern unsigned char team_names;
extern unsigned char text_buffer[];
extern int graphics_buffer;
extern int app_instance;
extern int scratch_buffer;
extern int active_control;
extern unsigned int results_roll_step;
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int upper_case(unsigned char *text);
int restore_screen(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int control_under_mouse(void);
char * last_name(char *name);
int strcpy();

void network_results_roll_step(void)
{
    int this_participant;
    int i;
    int the_counter;
    char the_text[52];
    int place_6;
    int team_k;
    char *name_index;
    int this_x;

    i = roll_y;
    place_6 = (int)(unsigned char)roll_row;
    results_roll_step++;
    if ((int)results_roll_step < 3) {
        goto function_done;
    counter_dead_jump:
        goto counter_reset_done;
    }
    results_roll_step = 0;
counter_reset_done:
    restore_screen();
    if (0x1a < roll_length) {
        roll_length = 0x1a;
    }
    roll_length = race_finishers.count < roll_length ? race_finishers.count : roll_length;
    if ((int)(unsigned char)roll_length == place_6) {
        roll_row = 0;
        place_6 = (int)(unsigned char)roll_row;
    }
    i = 0x46;
    for (the_counter = 0; the_counter < 8; the_counter = the_counter + 1) {
        if ((int)(unsigned char)roll_length > place_6) {
            this_participant = (int)race_results[place_6].driver;
            team_k = (int)race_results[place_6].team;
            if (race_results[place_6].team != -1) {
                this_participant = (int)race_results[place_6].driver;
                team_k = (int)race_results[place_6].team;
                name_index = last_name(driver_name(this_participant));
                draw_picture(place_6, 0x32, i - 3, 0x21, 0x21, scratch_buffer);
                draw_picture(teams[team_k].livery, 0x136, i, 0x80, 0x1e, graphics_buffer);
                i = i + 3;
                if (teams[team_k].control == 1) {
                    draw_aligned_text(name_index, 0x82, i, 0xe0, 0, 0);
                }
                else {
                    draw_aligned_text(name_index, 0x82, i, 0xdc, 0, 0);
                }
                draw_aligned_text(&team_names + (unsigned int)teams[team_k].name * 0x14, 0x1cc, i,
                    0xe0, 0, 0);
                i = i + 0x20;
                place_6 = place_6 + 1;
                roll_row++;
            }
            else {
                roll_row = 0;
            }
        }
        else {
            roll_row = 0;
        }
    }
    if ((control_under_mouse() == 1) && (active_control == 1)) {
        draw_control(1, 0x40);
    }
    else {
        draw_control(1, 0);
    }
    strcpy(the_text, &last_grand_prix);
    upper_case(the_text);
    this_x = draw_aligned_text(load_text(0x7d2), 0x15, 0x1b, 10, 0, 0);
    draw_aligned_text(the_text, this_x, 0x1b, 10, 0, 0);
    this_x = draw_aligned_text(load_text(0x7d2), 0x13, 0x19, 0xdc, 0, 0);
    draw_aligned_text(the_text, this_x, 0x19, 0xe0, 0, 0);
    show_area(0, 0, 0x280, 0x1e0);
function_done:
    ;
}
