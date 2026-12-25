/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004aa220.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "network_state.h"
#include "text.h"
#include "result.h"
#include "car.h"
#include "driver.h"
#include "team.h"
#include "message_type.h"

extern char team_names;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
int draw_text();
unsigned char * driver_name(int driver);
int draw_page_background(char background);
struct finisher slowest_allowed_time(void);
int play_commentary(int kind, unsigned int flags, int phrase, int value_1, int value_2, int value_3, int value_4);
unsigned int time_is_longer(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags, ...);
int rand();
int sprintf();

void draw_failed_to_qualify_page(void)
{
    int x4_4;
    int this_car_index;
    struct finisher the_slowest;
    int x2_4;
    int last_id_m;
    char packet_5[432];
    int this_index;
    int packet_entries_2;
    int failures;
    int the_row;
    char *this_cursor;
    int x1_4;
    struct {
        short minutes;
        short seconds;
    } difference_m;
    int total_count_8;
    int f;
    short delta_millis_2;
    int the_first_three;
    int initial_zero_l;
    char unused_13[12];
    int displayed_a;
    int this_ranking[39];
    int x_3;
    char this_text[200];
    char unused_14[8];

    initial_zero_l = 0;
    x1_4 = 0x32;
    x2_4 = 0x9b;
    x4_4 = 0xdc;
    x_3 = 0x122;
    the_first_three = 0;
    last_id_m = 0;
    this_cursor = packet_5 + 0x10;
    packet_entries_2 = 0;
    draw_page_background(0x5e);
    if (qualifying_times.count != 0) {
        the_slowest = slowest_allowed_time();
    }
    failures = 0;
    for (this_index = 0; this_index < qualifying_times.count; this_index = this_index + 1) {
        if (time_is_longer(0, (int)qualifying_times.rows[this_index].minutes,
            (int)qualifying_times.rows[this_index].seconds,
            (int)qualifying_times.rows[this_index].fraction, 0,
            (int)the_slowest.minutes,
            (int)the_slowest.seconds,
            (int)the_slowest.fraction) != 0) {
            failures = failures + 1;
        }
    }
    text_colour = 0xb;
    draw_text(load_text(0x26ce), 0x32, 0x32, 6);
    text_colour = 0xdc;
    draw_text(load_text(0x26cf), 0x32, 0x46, 0);
    text_colour = 0xb;
    draw_text(load_text(0x26d0), x1_4, 0x78, 0);
    draw_text(load_text(0x26d1), x2_4, 0x78, 0);
    draw_text(load_text(0x26d2), x4_4, 0x78, 0);
    draw_text(load_text(0x26d3), x_3, 0x78, 0);
    total_count_8 = qualifying_times.count;
    if (3 < failures) {
        for (this_index = 0; this_index < failures; this_index = this_index + 1) {
            this_ranking[this_index + 3] = total_count_8 - (failures - this_index);
        }
        this_ranking[0] = total_count_8 - 3;
        this_ranking[1] = total_count_8 - 2;
        this_ranking[2] = total_count_8 - 1;
    }
    else {
        for (this_index = 0; this_index < failures; this_index = this_index + 1) {
            this_ranking[this_index] = total_count_8 - (failures - this_index);
        }
    }
    displayed_a = 0;
    f = 0x76;
    for (the_row = 0; the_row < failures; the_row = the_row + 1) {
        this_index = this_ranking[the_row];
        this_car_index = (int)qualifying_times.rows[this_index].car;
        f = f + 0x10;
        displayed_a = displayed_a + 1;
        if ((3 < failures) && (the_row == 3)) {
            text_colour = 0xdc;
            f = f + 6;
            draw_text(load_text(0x3b2e), x1_4, f, 0);
            f = f + 0x36;
        }
        if (displayed_a < 0x10) {
            if (teams[cars[this_car_index].team].control == 1) {
                text_colour = 100;
                if (the_row < 3) {
                    the_first_three = the_first_three + 1;
                    last_id_m = (int)drivers[cars[this_car_index].driver].id;
                }
            }
            else {
                text_colour = 0xb;
            }
            draw_text(driver_name((int)cars[this_car_index].driver),
                x1_4, f, 0);
            draw_text(&team_names +
                (unsigned int)teams[cars[this_car_index].team].name * 0x14,
                x2_4, f, 0);
            sprintf(this_text, "%.2d:%.2d.%.3d",
                (int)qualifying_times.rows[this_index].minutes,
                (int)qualifying_times.rows[this_index].seconds,
                (int)qualifying_times.rows[this_index].fraction);
            draw_text(this_text, x4_4, f, 0);
            difference_m.minutes = qualifying_times.rows[this_index].minutes - the_slowest.minutes;
            difference_m.seconds = qualifying_times.rows[this_index].seconds - the_slowest.seconds;
            delta_millis_2 = qualifying_times.rows[this_index].fraction - the_slowest.fraction;
            if (delta_millis_2 < 0) {
                delta_millis_2 = delta_millis_2 + 1000;
                difference_m.seconds--;
            }
            if (difference_m.seconds < 0) {
                difference_m.seconds = difference_m.seconds + 0x3c;
                difference_m.minutes--;
            }
            if (difference_m.minutes < 0) {
                draw_text(load_text(0x26d4), x_3, f, 0);
            }
            else {
                sprintf(this_text, "%.2d:%.2d.%.3d", (int)difference_m.minutes, (int)difference_m.seconds,
                    (int)delta_millis_2);
                draw_text(this_text, x_3, f, 0);
            }
            if ((network.mode != 0) && (network.player == 0)) {
                this_cursor[0] = cars[this_car_index].driver;
                this_cursor[1] = cars[this_car_index].team;
                this_cursor[3] = text_colour;
                this_cursor[4] = (unsigned char)difference_m.minutes;
                this_cursor[5] = (unsigned char)difference_m.seconds;
                *(short *)(this_cursor + 6) = delta_millis_2;
                this_cursor = this_cursor + 8;
                this_cursor[4] = qualifying_times.rows[this_index].minutes;
                this_cursor[5] = qualifying_times.rows[this_index].seconds;
                *(short *)(this_cursor + 6) = qualifying_times.rows[this_index].fraction;
                this_cursor = this_cursor + 8;
                packet_entries_2 = packet_entries_2 + 1;
            }
        }
    }
    text_colour = 100;
    sprintf(this_text, load_text(0x2670), (int)the_slowest.minutes,
        (int)the_slowest.seconds, (int)the_slowest.fraction);
    draw_text(this_text, 0x32, f + 0x20, 0);
    sprintf(this_text, load_text(0x26d5), (int)qualifying_times.rows[0].minutes, (int)qualifying_times.rows[0].seconds, (int)qualifying_times.rows[0].fraction);
    draw_text(this_text, 0x32, f + 0x30, 0);
    if ((network.mode != 0) && (network.player == 0)) {
        packet_5[0] = (unsigned char)packet_entries_2;
        packet_5[4] = (unsigned char)the_slowest.minutes;
        packet_5[5] = (unsigned char)the_slowest.seconds;
        *(short *)(packet_5 + 6) = the_slowest.fraction;
        packet_5[12] = qualifying_times.rows[0].minutes;
        packet_5[13] = qualifying_times.rows[0].seconds;
        *(short *)(packet_5 + 14) = qualifying_times.rows[0].fraction;
        send_packet(MSG_FAILED_TO_QUALIFY, 0, TO_OTHERS, 0, (int)packet_5, (((this_cursor - packet_5) >> 2) >> 1) << 3);
    }
    if (network.mode != 0) {} else {
        if (1 < the_first_three) {
            play_commentary(0x49, 1, 0x15, 0, 0, 0, 0);
        }
        else if (the_first_three == 1) {
            play_commentary(0x49, 1, 0x13, last_id_m, 0, 0, 0);
        }
        else {
            this_car_index = (rand() * 3) / 0x7fff;
            switch (this_car_index) {
            case 0:
                play_commentary(0x49, 1, 0xe, (int)drivers[qualifying_times.rows[0].driver].id, 0, 0, 0);
                break;
            case 1:
                if (failures == 0) {
                    play_commentary(0x49, 1, 0x10, 0, 0, 0, 0);
                }
                else if (failures == 1) {
                    play_commentary(0x49, 1, 0x12, 0, 0, 0, 0);
                }
                else {
                    if (3 < failures) {
                        failures = 3;
                    }
                    play_commentary(0x49, 1, 0x11, failures, 0, 0, 0);
                }
                break;
            case 2:
                play_commentary(0x49, 1, 0x16, (int)drivers[qualifying_times.rows[0].driver].id, 0, 0, 0);
                break;
            }
        }
    }
}
