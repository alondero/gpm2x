/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ec540.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

#include "driver.h"
#include "team.h"

extern int roll_y;
extern int active_control;
extern unsigned char roll_row;
extern short current_year;
extern unsigned char text_buffer[];
extern int graphics_buffer;
extern struct driver *drivers_by_points[];
extern int app_instance;
extern int page_choice_1;
unsigned char * driver_name_from_byte(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text();
int restore_screen(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int control_under_mouse(void);
int restore_area(int x, int y, int width, int height);
int sprintf();

void scroll_drivers_roll(void)
{
    int this_roll_row;
    int x_3;
    int y_3;
    char this_text[52];
    int unread_8;

    y_3 = roll_y;
    this_roll_row = (int)(unsigned char)roll_row;
    unread_8 = 0;
    restore_screen();
    while (y_3 < 0x168 && page_choice_1 > this_roll_row) {
        sprintf(this_text, "%d", drivers_by_points[this_roll_row]->position + 1);
        draw_aligned_text(this_text, 0x34, y_3 + 5, 10, 0, 0);
        draw_aligned_text(this_text, 0x32, y_3 + 3, 0xdc, 0, 0);
        if ((drivers_by_points[this_roll_row]->team < 0xd) &&
            (teams[drivers_by_points[this_roll_row]->team].control !=
            2)) {
            draw_picture(teams[drivers_by_points[this_roll_row]->team].livery, 100,
                y_3, 0x80, 0x1e, graphics_buffer);
        }
        y_3 = y_3 + 3;
        draw_aligned_text(driver_name_from_byte(drivers_by_points[this_roll_row]->id), 0xf2, y_3 + 2, 10, 0, 0);
        if (teams[drivers_by_points[this_roll_row]->team].control ==
            1) {
            draw_aligned_text(driver_name_from_byte(drivers_by_points[this_roll_row]->id), 0xf0, y_3, 0xe0, 0, 0);
        }
        else {
            draw_aligned_text(driver_name_from_byte(drivers_by_points[this_roll_row]->id), 0xf0, y_3, 0xdc, 0, 0);
        }
        sprintf(this_text, "%d", drivers_by_points[this_roll_row]->season_points);
        draw_aligned_text(this_text, 0x21e, y_3 + 2, 10, 0, 0);
        draw_aligned_text(this_text, 0x21c, y_3, 0xdc, 0, 0);
        y_3 = y_3 + 0x20;
        this_roll_row = this_roll_row + 1;
    }
    roll_y = roll_y - 4;
    if (roll_y < 0x28) {
        roll_y = roll_y + 0x23;
        roll_row++;
        if ((int)(unsigned char)roll_row == page_choice_1) {
            roll_y = 0x168;
            roll_row = 0;
        }
    }
    restore_area(0x32, 0x28, 0x244, 0x1e);
    restore_area(0x32, 0x168, 0x244, 0x1a);
    if ((control_under_mouse() == 1) && (active_control == 1)) {
        draw_control(1, 0x40);
    }
    else {
        draw_control(1, 0);
    }
    draw_aligned_text(load_text(0x22fc), 0x16, 0x1b, 10, 0, 0);
    x_3 = draw_aligned_text(load_text(0x22fc), 0x13, 0x18, 0xdc, 0, 0);
    sprintf(this_text, "%d", (int)current_year);
    draw_aligned_text(this_text, x_3 + 9, 0x1b, 10, 0, 0);
    draw_aligned_text(this_text, x_3 + 6, 0x18, 0xe0, 0, 0);
    show_area(0x13, 0x14, 0x24e, 0x1e);
    show_area(0x32, 0x3c, 0x24e, 300);
}
