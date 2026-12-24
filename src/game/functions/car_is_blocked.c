/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049aa90.

#include "place.h"
#include "network_state.h"
#include "course.h"
#include "text.h"
#include "car.h"
#include "driver.h"
#include "message_type.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern char car_incident[];
extern short track_points;
extern short car_count;
extern int track_picture;
extern short car_ahead;
extern unsigned char session_type;
extern short race_view_on;
extern short track_path;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int points_are_close();
extern int driver_name();
extern int finish_lap();
extern struct map_point point_beside_car();
extern int play_commentary();
extern int report_incident();
extern int show_network_message();
extern int send_race_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();

int car_is_blocked(int car, int other_x, int other_y)
{
    struct map_point the_place;
    int track_position_3;
    char flag;
    int this_flag;
    char first_race_text[100];
    int car_a;
    int track_position_2;

    for (car_a = 0; car_count > car_a; car_a++) {
        if (cars[car_a].status >= STATUS_NOT_RUNNING) {
            continue;
        }
        if (cars[car_a].state == CAR_STARTING) {
            continue;
        }
        if (cars[car_a].state == CAR_FINISHED) {
            continue;
        }
        if (cars[car_a].state == CAR_OUT) {
            continue;
        }
        if (cars[car_a].state == CAR_IN_GARAGE) {
            continue;
        }
        if (cars[car_a].state == CAR_IN_PIT) {
            continue;
        }
        if (cars[car_a].state == CAR_ON_GRID) {
            continue;
        }
        if (cars[car_a].state == CAR_NOT_IN_SESSION) {
            continue;
        }
        if (car_a == car) {
            continue;
        }
        if (cars[car_a].hidden != 0) {
            continue;
        }
        if (points_are_close(cars[car_a].x, cars[car_a].y, other_x, other_y, 9) == 1) {
            if (cars[car_a].track_position > cars[car].track_position) {
                track_position_3 = cars[car_a].track_position - cars[car].track_position;
            }
            else {
                track_position_3 = cars[car].track_position - cars[car_a].track_position;
            }
            if (track_position_3 > 0x1f4 && cars[car].track_position > 0x32 && cars[car_a].track_position > 0x32) {
                continue;
            }
            if (session_type != 5 && race_view_on == 0) {
                return 0;
            }
            if (session_type == 5) {
                if (cars[car_a].position < cars[car].position) {
                    car_ahead = car_a;
                    return 1;
                }
            }
            else {
            }
            if (cars[car_a].track_position > cars[car].track_position) {
                if (drivers[cars[car_a].driver].experience >= rand() * 0x39 / 0x7fff || cars[car_a].lap < 2 || cars[car_a].orders == 2 || track_position_3 <= 0x10) {
                    this_flag = 0;
                    if (race_view_on != 0) {
                        track_position_2 = cars[car_a].track_position;
                        cars[car_a].track_position = cars[car].track_position + 0x12;
                        if (cars[car_a].track_position < 0xc8 && track_points - 0x1f4 < track_position_2) {
                            finish_lap(car_a);
                        }
                        if (cars[car_a].track_position >= track_path * 2) {
                            cars[car_a].track_position = (cars[car_a].track_position - track_path * 2) + 2;
                        }
                        cars[car_a].x = course.points[cars[car_a].track_position >> 1].x;
                        cars[car_a].y = course.points[cars[car_a].track_position >> 1].y;
                        if (cars[car_a].lane_marker == 0x72 || cars[car_a].lane_marker == 0x71 || cars[car_a].lane_marker == 0x3e8) {
                            this_flag = 1;
                        }
                    }
                    if (this_flag != 0) {
                        the_place = point_beside_car(car_a, 7);
                        flag = 1;
                        track_position_3 = ((unsigned char (*)[640])(the_place.x + 3))[the_place.y + 3][track_picture];
                        if (track_position_3 < 0x60 || track_position_3 > 0x75) {
                            flag = 0;
                        }
                        track_position_3 = ((unsigned char (*)[640])(the_place.x - 3))[the_place.y - 3][track_picture];
                        if (track_position_3 < 0x60 || track_position_3 > 0x75) {
                            flag = 0;
                        }
                        if (flag == 0) {
                            the_place = point_beside_car(car_a, -7);
                            flag = 1;
                            track_position_3 = ((unsigned char (*)[640])(the_place.x + 3))[the_place.y + 3][track_picture];
                            if (track_position_3 < 0x60 || track_position_3 > 0x75) {
                                flag = 0;
                            }
                            track_position_3 = ((unsigned char (*)[640])(the_place.x - 3))[the_place.y - 3][track_picture];
                            if (track_position_3 < 0x60 || track_position_3 > 0x75) {
                                flag = 0;
                            }
                            if (flag == 0) {
                                car_ahead = car_a;
                                return 1;
                            }
                        }
                        if (cars[car_a].orders == 1) {
                            car_ahead = car_a;
                            play_commentary(0x3d, 0, 1, drivers[cars[car_ahead].driver].id, 0, 0, 0);
                            if (rand() * 0x64 / 0x7fff == 0) {
                                cars[car_a].pit_request = 3;
                                report_incident(0xa, car_a, -1);
                                sprintf((int)first_race_text, load_text(0x230a), driver_name(cars[car_a].driver));
                                if (network.mode != 0) {
                                    send_race_text(1, TO_EVERYONE, main_window, (int)first_race_text, load_text(0x2308), 0);
                                }
                                else {
                                    if (race_view_on != 0) {
                                        show_network_message(main_window, (int)first_race_text, load_text(0x2308), 0);
                                    }
                                }
                            }
                            return 1;
                        }
                        cars[car_a].x = the_place.x;
                        cars[car_a].y = the_place.y;
                        cars[car_a].lane_marker = 0x73;
                        if (cars[car_a].gear > 0) {
                            cars[car_a].gear--;
                        }
                        if (cars[car_ahead].position > 5 && car_incident[car_ahead] == 0 && rand() * 0x1f / 0x7fff == 0 && cars[car_ahead].state != CAR_IN_PIT_LANE && cars[car_ahead].state != CAR_IN_PIT && cars[car_ahead].lap > 0xa) {
                            play_commentary(0x3d, 0, 2, drivers[cars[car_ahead].driver].id, 0, 0, 0);
                        }
                    }
                    else {
                        if (session_type == 5 && rand() * 0x33 / 0x7fff == 0 && cars[car].lap > 0xa && car_incident[car] == 0 && car_incident[car_a] == 0) {
                            play_commentary(0x43, 0, 5, drivers[cars[car].driver].id, drivers[cars[car_a].driver].id, 0, 0);
                        }
                    }
                }
                else {
                    car_ahead = car_a;
                    return 1;
                }
            }
        }
    }
    return 0;
}
