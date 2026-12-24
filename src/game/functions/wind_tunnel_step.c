/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045e370.

#include "speed.h"
#include "chassis.h"

extern unsigned char wind_tunnel_target_drop;
extern unsigned short tunnel_points[];
extern unsigned short tunnel_points_y[];
extern unsigned short tunnel_point;
extern int wind_tunnel_straight_speed;
extern unsigned short tunnel_last_point;
extern unsigned short tunnel_point_count;
extern unsigned char wind_tunnel_ticks;
extern int wind_tunnel_state;
extern int wind_tunnel_corner_speed;
extern int page_choice_2;
extern short player_team;
extern int glyph_index;
extern int draw_line();
extern int stop_page_timer();
extern int show_area();
extern int draw_wind_tunnel_speeds();
extern int restore_area();
extern int rand();

void wind_tunnel_step(void)
{
    int front_wing_9;
    int left_2;
    int tunnel_point_7;
    int top_6;
    unsigned char flag_a;
    int rear_wing_2;
    int i;
    int j;
    int this_bottom;
    int the_area_bottom;
    int this_right;
    int last_x;

    flag_a = 0;
    if (wind_tunnel_state == 3) {
        if (wind_tunnel_straight_speed > 8) {
            wind_tunnel_straight_speed -= 8;
        }
        else {
            wind_tunnel_straight_speed = 0;
        }
        if (wind_tunnel_corner_speed > 7) {
            wind_tunnel_corner_speed -= 7;
        }
        else {
            wind_tunnel_corner_speed = 0;
            if (wind_tunnel_straight_speed == 0) {
            }
        }
    }
    else {
        if (wind_tunnel_state == 1) {
            if (straight_speeds[player_team][page_choice_2].speed[0] - wind_tunnel_target_drop > wind_tunnel_straight_speed) {
                wind_tunnel_straight_speed += 8;
            }
            else {
                flag_a = 1;
            }
            if (corner_speeds[player_team][page_choice_2].speed[0] - wind_tunnel_target_drop > wind_tunnel_corner_speed) {
                wind_tunnel_corner_speed += 7;
            }
            else {
                if (flag_a == 1) {
                    wind_tunnel_state = 2;
                }
            }
            wind_tunnel_straight_speed = wind_tunnel_straight_speed > 1 ? wind_tunnel_straight_speed : 1;
            wind_tunnel_corner_speed = wind_tunnel_corner_speed > 1 ? wind_tunnel_corner_speed : 1;
        }
        else {
            if (wind_tunnel_state == 2) {
                if (rand() * 2 / 0x7fff == 1) {
                    if (corner_speeds[player_team][page_choice_2].speed[0] - wind_tunnel_target_drop > wind_tunnel_corner_speed) {
                        wind_tunnel_corner_speed += rand() * 6 / 0x7fff;
                    }
                    else {
                        wind_tunnel_corner_speed -= rand() * 6 / 0x7fff;
                    }
                }
                if (rand() * 2 / 0x7fff == 1) {
                    if (straight_speeds[player_team][page_choice_2].speed[0] - wind_tunnel_target_drop > wind_tunnel_straight_speed) {
                        wind_tunnel_straight_speed += rand() * 6 / 0x7fff;
                    }
                    else {
                        wind_tunnel_straight_speed -= rand() * 6 / 0x7fff;
                    }
                }
                wind_tunnel_straight_speed = wind_tunnel_straight_speed > 1 ? wind_tunnel_straight_speed : 1;
                wind_tunnel_corner_speed = wind_tunnel_corner_speed > 1 ? wind_tunnel_corner_speed : 1;
            }
        }
    }
    i = 0x3e7;
    j = 0x3e7;
    this_right = 0;
    this_bottom = 0;
    last_x = 0;
    the_area_bottom = 0;
    glyph_index = 0xb;
    for (tunnel_point_7 = tunnel_point; tunnel_last_point - 0x18 > tunnel_point_7; tunnel_point_7 += 0x18) {
        left_2 = tunnel_points[tunnel_point_7 * 2];
        top_6 = tunnel_points_y[tunnel_point_7 * 2];
        this_right = tunnel_points[(tunnel_point_7 + 8) * 2];
        this_bottom = tunnel_points_y[(tunnel_point_7 + 8) * 2];
        i = (left_2 < this_right ? left_2 : this_right) < i ? (left_2 < this_right ? left_2 : this_right) : i;
        j = (top_6 < this_bottom ? top_6 : this_bottom) < j ? (top_6 < this_bottom ? top_6 : this_bottom) : j;
        last_x = (last_x > this_right ? last_x : this_right) > left_2 ? (last_x > this_right ? last_x : this_right) : left_2;
        the_area_bottom = (the_area_bottom > this_bottom ? the_area_bottom : this_bottom) > top_6 ? (the_area_bottom > this_bottom ? the_area_bottom : this_bottom) : top_6;
        draw_line(left_2, top_6, this_right, this_bottom, 0xdc);
        draw_line(left_2 + 5, top_6 - 0xa, this_right + 5, this_bottom - 0xa, 0xb);
        draw_line(left_2 + 3, top_6 - 5, this_right + 3, this_bottom - 5, 0xa);
    }
    show_area(0x1e, 0x8c, 0x258, 0xc8);
    for (tunnel_point_7 = tunnel_point; tunnel_last_point - 0x18 > tunnel_point_7; tunnel_point_7 += 0x18) {
        left_2 = tunnel_points[tunnel_point_7 * 2];
        top_6 = tunnel_points_y[tunnel_point_7 * 2];
        this_right = tunnel_points[(tunnel_point_7 + 8) * 2];
        this_bottom = tunnel_points_y[(tunnel_point_7 + 8) * 2];
        i = left_2 < this_right ? left_2 : this_right;
        j = (top_6 < this_bottom ? top_6 : this_bottom) - 0xa;
        last_x = (left_2 > this_right ? left_2 : this_right) + 5;
        the_area_bottom = (top_6 > this_bottom ? top_6 : this_bottom) + 5;
        restore_area(i, j, last_x - i, the_area_bottom - j);
    }
    tunnel_point = tunnel_point + 8;
    if (wind_tunnel_state == 3) {
        if (tunnel_last_point < tunnel_point) {
            stop_page_timer();
            wind_tunnel_state = 0;
            goto LAB_0045e8f1;
        }
    LAB_0045e8f1:
        ;
    }
    else {
        if (tunnel_point_count > tunnel_last_point) {
            tunnel_last_point = tunnel_last_point + 8;
        }
        if (tunnel_point >= 0x18) {
            tunnel_point = 0;
        }
    }
    if ((unsigned char)wind_tunnel_ticks < 0x32 || wind_tunnel_state == 3) {
        draw_wind_tunnel_speeds(1);
        if (wind_tunnel_ticks++ >= 0x31) {
            wind_tunnel_state = 4;
        }
    }
    else {
        if (wind_tunnel_state == 4) {
            if (straight_speeds[player_team][page_choice_2].speed[0] > wind_tunnel_straight_speed) {
                wind_tunnel_straight_speed++;
            }
            else {
                if (straight_speeds[player_team][page_choice_2].speed[0] < wind_tunnel_straight_speed) {
                    wind_tunnel_straight_speed--;
                }
            }
            if (corner_speeds[player_team][page_choice_2].speed[0] > wind_tunnel_corner_speed) {
                wind_tunnel_corner_speed++;
            }
            else {
                if (corner_speeds[player_team][page_choice_2].speed[0] < wind_tunnel_corner_speed) {
                    wind_tunnel_corner_speed--;
                }
            }
            draw_wind_tunnel_speeds(1);
        }
        else {
            wind_tunnel_straight_speed = straight_speeds[player_team][page_choice_2].speed[0];
            wind_tunnel_corner_speed = corner_speeds[player_team][page_choice_2].speed[0];
            front_wing_9 = chassis[player_team][page_choice_2].front_wing;
            rear_wing_2 = chassis[player_team][page_choice_2].rear_wing;
            if (front_wing_9 < 1 && rear_wing_2 < 1) {
                wind_tunnel_straight_speed -= 0x19;
                wind_tunnel_corner_speed -= 0x19;
            }
            if (rear_wing_2 < front_wing_9) {
                if (front_wing_9 - rear_wing_2 > 0x1e) {
                    wind_tunnel_straight_speed -= (front_wing_9 - rear_wing_2) + 0xf >> 2;
                    wind_tunnel_corner_speed -= (front_wing_9 - rear_wing_2) + 0xf >> 2;
                }
            }
            else {
                if (rear_wing_2 - front_wing_9 > 0x1e) {
                    wind_tunnel_straight_speed -= (rear_wing_2 - front_wing_9) + 0xf >> 2;
                    wind_tunnel_corner_speed -= (rear_wing_2 - front_wing_9) + 0xf >> 2;
                }
            }
            draw_wind_tunnel_speeds(1);
        }
    }
}
