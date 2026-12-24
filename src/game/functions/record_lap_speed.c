/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a10c0.

#include "car.h"

extern short focus_car;
extern short race_view_on;
extern unsigned char session_type;
extern int draw_line();
extern int find_window();
extern int paint_telemetry_window();
extern int push_window();
extern int pop_window();
extern int rand();

void record_lap_speed(int car, int speed)
{
    int window_2;
    unsigned char *best_speed_2;
    int top_6;
    unsigned char *lap_speed_k;
    int flag_a;
    int this_left;
    short *the_sample_count;
    int the_bottom;

    the_sample_count = &cars[car].sample_count;
    lap_speed_k = &cars[car].lap_speed[*the_sample_count];
    best_speed_2 = &cars[car].best_speed[*the_sample_count];
    if (*the_sample_count >= 0xdc) {
    }
    else {
        if (session_type == 5) {
            flag_a = 1;
        }
        else {
            flag_a = 0;
        }
        speed -= rand() * 0x258 / 0x7fff;
        speed = speed / 0x64;
        if (speed > 0xff) {
            speed = 0xff;
        }
        if (speed < 0) {
            speed = 0;
        }
        cars[car].lap_speed[*the_sample_count] = (char)speed;
        cars[car].lap_zone[*the_sample_count] = cars[car].speed_class;
        if (race_view_on == 0) {
            return;
        }
        else {
            if (focus_car == car) {
                window_2 = find_window(3);
                if (window_2 != -1) {
                    push_window(window_2);
                    this_left = *the_sample_count + 0x17;
                    if (*the_sample_count != 0) {
                        top_6 = 0xb6 - (lap_speed_k[-1] >> 1);
                    }
                    else {
                        top_6 = 0xb6;
                    }
                    the_bottom = 0xb6 - (*lap_speed_k >> 1);
                    top_6 = top_6 < 0xaa ? top_6 : 0xaa;
                    the_bottom = the_bottom < 0xaa ? the_bottom : 0xaa;
                    draw_line(this_left, top_6, this_left + 1, the_bottom, 0x19);
                    draw_line(this_left + 1, top_6, this_left + 2, the_bottom, 0x19);
                    if (cars[car].laps_since_pit > flag_a) {
                        if (*the_sample_count != 0) {
                            top_6 = (best_speed_2[-1] - lap_speed_k[-1] >> 3) + 0x94;
                        }
                        else {
                            top_6 = 0x94;
                        }
                        the_bottom = (*best_speed_2 - *lap_speed_k >> 3) + 0x94;
                        top_6 = top_6 < 0xaa ? top_6 : 0xaa;
                        the_bottom = the_bottom < 0xaa ? the_bottom : 0xaa;
                        draw_line(this_left, top_6, this_left + 1, the_bottom, 0xe0);
                        draw_line(this_left, top_6 + 1, this_left + 1, the_bottom + 1, 0xe0);
                    }
                    paint_telemetry_window();
                    pop_window();
                }
            }
        }
    }
}
