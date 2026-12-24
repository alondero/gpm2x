/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a0c50.

#include "car.h"

extern short race_team;
extern short race_view_on;
extern unsigned char session_type;
extern short race_seat;
extern int draw_line();

void draw_speed_graph(int car)
{
    int best_sample;
    int top_3;
    int the_bottom;
    unsigned char *best_speed_5;
    unsigned char *lap_speed_k;
    int left_2;
    int flag_a;
    int top_4;
    int i;
    int speed_now_2;
    int the_right;

    i = 0;
    lap_speed_k = (unsigned char *)cars[car].lap_speed;
    best_speed_5 = (unsigned char *)cars[car].best_speed;
    if (race_view_on == 0 || cars[car].seat != race_seat || cars[car].team != race_team) {
    }
    else {
        if (session_type == 5) {
            flag_a = 1;
        }
        else {
            flag_a = 0;
        }
        if (cars[car].laps_since_pit > flag_a) {
            left_2 = 0x17;
            the_right = left_2;
            top_3 = 0x94;
            top_4 = 0xb6;
            for (i = 0; i < 0xdc; i++) {
                the_bottom = 0xb6 - (*best_speed_5 >> 1);
                best_speed_5++;
                the_bottom = the_bottom < 0xaa ? the_bottom : 0xaa;
                top_4 = top_4 < 0xaa ? top_4 : 0xaa;
                draw_line(left_2, top_4, the_right, the_bottom, 0x40);
                draw_line(left_2, top_4 + 1, the_right, the_bottom + 1, 0x40);
                left_2 = the_right;
                the_right++;
                top_4 = the_bottom;
            }
        }
        best_speed_5 = (unsigned char *)cars[car].best_speed;
        left_2 = 0x17;
        the_right = left_2;
        top_3 = 0xb6;
        top_4 = top_3;
        top_3 = 0xb6 - (cars[car].lap_speed[0] >> 1);
        top_4 = (*best_speed_5 - *lap_speed_k >> 3) + 0x94;
        for (i = 0; cars[car].sample_count > i; i++) {
            the_bottom = 0xb6 - (*lap_speed_k >> 1);
            the_bottom = the_bottom < 0xaa ? the_bottom : 0xaa;
            top_3 = top_3 < 0xaa ? top_3 : 0xaa;
            draw_line(left_2, top_3, the_right, the_bottom, 0x19);
            draw_line(left_2 + 1, top_3, the_right + 1, the_bottom, 0x19);
            top_3 = the_bottom;
            lap_speed_k++;
            left_2 = the_right;
            the_right++;
        }
        lap_speed_k = (unsigned char *)cars[car].lap_speed;
        best_speed_5 = (unsigned char *)cars[car].best_speed;
        if (cars[car].laps_since_pit > flag_a) {
            left_2 = 0x17;
            the_right = left_2;
            for (i = 0; cars[car].sample_count > i; i++) {
                best_sample = *best_speed_5;
                speed_now_2 = *lap_speed_k;
                the_bottom = (best_sample - speed_now_2) / 8 + 0x94;
                the_bottom = the_bottom < 0xaa ? the_bottom : 0xaa;
                top_4 = top_4 < 0xaa ? top_4 : 0xaa;
                draw_line(left_2, top_4, the_right, the_bottom, 0xe0);
                draw_line(left_2, top_4 + 1, the_right, the_bottom + 1, 0xe0);
                top_4 = the_bottom;
                best_speed_5++;
                lap_speed_k++;
                left_2 = the_right;
                the_right++;
            }
        }
    }
}
