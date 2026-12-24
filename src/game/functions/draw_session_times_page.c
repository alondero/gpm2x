/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a9420.

#include "text.h"
#include "result.h"
#include "control.h"
#include "car.h"
#include "team.h"

extern char weather_now;
extern unsigned char session_type;
extern int shown_grid_slots[];
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int icon_bar_pictures;
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int draw_picture();
extern int mark_qualifiers();
extern int draw_qualifying_times_page();
struct finisher slowest_allowed_time(void);
extern int time_is_longer();
extern int car_is_running();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();

void draw_session_times_page(void)
{
    int grid_slot_4;
    int y;
    int x;
    char this_unused[8];
    struct finisher slowest_time;
    char lap_records[208];
    char *the_entry;
    char text_9[252];
    int car_2;
    int this_count;
    int count;

    grid_slot_4 = 0;
    the_entry = lap_records;
    count = 1;
    mark_qualifiers();
    if (qualifying_times.count != 0) {
        slowest_time = slowest_allowed_time();
    }
    page_controls[1].value = 0;
    draw_qualifying_times_page();
    for (grid_slot_4 = 0; grid_slot_4 < 0x1a; grid_slot_4++) {
        for (car_2 = 0; car_2 < 0x27; car_2++) {
            shown_grid_slots[car_2] = 0;
        }
    }
    this_count = 0;
    for (grid_slot_4 = 0; grid_slot_4 < 0x1a; grid_slot_4++) {
        if (this_count >= 0xd) {
            x = 0x144;
        }
        else {
            x = 7;
        }
        y = (this_count >= 0xd ? this_count - 0xd << 4 : this_count << 4) + 0x98;
        for (car_2 = 0; car_2 < 0x27; car_2++) {
            if (cars[car_2].grid_slot == grid_slot_4 && shown_grid_slots[car_2] == 0) {
                if ((cars[car_2].status == STATUS_QUALIFYING || cars[car_2].status == STATUS_OUT_OF_QUALIFYING) != 0) {
                    shown_grid_slots[car_2] = 1;
                    break;
                }
            }
        }
        if (car_2 >= 0x27) {
            for (car_2 = 0; car_2 < 0x27; car_2++) {
                if (shown_grid_slots[car_2] == 0 && car_is_running(car_2) != 0 && cars[car_2].status < STATUS_NOT_RUNNING) {
                    shown_grid_slots[car_2] = 1;
                    break;
                }
            }
        }
        if (car_2 < 0x27) {
            if (this_count >= 0xd) {
                x = 0x144;
            }
            else {
                x = 7;
            }
            y = (this_count >= 0xd ? this_count - 0xd << 4 : this_count << 4) + 0x98;
            text_colour = 0xb;
            if (cars[car_2].qualifying_minutes != 0x270f) {
                if (time_is_longer(0, qualifying_times.rows[grid_slot_4].minutes, qualifying_times.rows[grid_slot_4].seconds, qualifying_times.rows[grid_slot_4].fraction, 0, slowest_time.minutes, slowest_time.seconds, slowest_time.fraction) != 0) {
                    qualifying_times.rows[grid_slot_4].qualified = 2;
                    text_colour = 0x64;
                }
                else {
                    qualifying_times.rows[grid_slot_4].qualified = 1;
                }
            }
            if (text_colour == 0xb) {
                if (teams[cars[car_2].team].control == 1) {
                    text_colour = 0xdc;
                }
                else {
                    text_colour = 0xb;
                }
            }
            if (cars[car_2].qualifying_minutes != 0x270f) {
                sprintf((int)text_9, "%.2d.", grid_slot_4 + 1);
            }
            else {
                strcpy((int)text_9, "--");
            }
            draw_text((int)text_9, x, y, 0);
            draw_text(driver_name(cars[car_2].driver), x + 0x16, y, 0);
            draw_text((int)(team_names + teams[cars[car_2].team].name * 0x14), x + 0x8a, y, 0);
            if (cars[car_2].qualifying_minutes == 0x270f) {
                if (cars[car_2].best_lap_is_new == 1) {
                    sprintf((int)text_9, load_text(0x1c87));
                }
                else {
                    strcpy((int)text_9, "--------");
                }
            }
            else {
                sprintf((int)text_9, "%.2d:%.2d.%.3d", qualifying_times.rows[grid_slot_4].minutes, qualifying_times.rows[grid_slot_4].seconds, qualifying_times.rows[grid_slot_4].fraction);
                if (text_colour == 0x64) {
                    page_controls[1].value = 1;
                }
            }
            draw_text((int)text_9, x + 0xe0, y, 0);
            if (session_type == 5) {
                if (cars[car_2].qualifying_minutes != 0x270f) {
                    if (cars[car_2].best_lap_number < 1 || cars[car_2].best_lap_number > 0xb) {
                        cars[car_2].best_lap_number = rand() * 2 / 0x7fff + 3;
                    }
                    sprintf((int)text_9, "%d", cars[car_2].best_lap_number);
                    the_entry[2] = cars[car_2].best_lap_number;
                }
                else {
                    sprintf((int)text_9, "--");
                }
                draw_text((int)text_9, x + 0x128 - text_width((int)text_9, 0), y, 0);
            }
            this_count++;
            the_entry += 8;
            count++;
        }
    }
    if (qualifying_times.count != 0) {
        sprintf((int)text_9, load_text(0x2670), slowest_time.minutes, slowest_time.seconds, slowest_time.fraction);
        text_colour = 0xdc;
        draw_text((int)text_9, 8, 0x178, 0);
    }
    text_colour = 0xdc;
    draw_picture(weather_now + 0x4e, 0x140, 0x176, 0x14, 0x14, icon_bar_pictures);
    draw_text(load_text(weather_now + 0x267b), 0x159, 0x178, 0);
}
