/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a2ce0.

#include "place.h"
#include "control.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern short track_points;
extern int show_page();
extern int panel_control;
extern int start_session();
extern char ui_mode;
extern int mouse_y;
extern short track_path_y[];
extern short focus_car;
extern int active_control;
extern short track_path[];
extern short car_count;
extern short grid_slots[];
extern int mouse_x;
extern struct map_point point_beside_car();
extern int save_or_load_grid();

void grid_editor_page_action(void)
{
    int flag_a;
    struct map_point place;
    int car;
    int track_position_2;
    int unread;
    int unread_9;
    int count;
    int place_x;

    flag_a = 0;
    place = point_beside_car(focus_car, cars[focus_car].lane_offset);
    place_x = place.x;
    unread_9 = place.y;
    switch (chosen_value()) {
    case 3:
        start_session(4);
        break;
    case 4:
        if (focus_car > 0) {
            focus_car = focus_car - 1;
        }
        else {
            focus_car = car_count - 1;
        }
        break;
    case 5:
        if (car_count - 1 <= focus_car) {
            focus_car = 0;
        }
        else {
            focus_car = focus_car + 1;
        }
        break;
    case 6:
        if (cars[focus_car].heading > 0) {
            cars[focus_car].heading = cars[focus_car].heading - 1;
        }
        else {
            cars[focus_car].heading = 0xf;
        }
        break;
    case 7:
        if (cars[focus_car].heading >= 0xf) {
            cars[focus_car].heading = 0;
        }
        else {
            cars[focus_car].heading = cars[focus_car].heading + 1;
        }
        break;
    case 0xa:
        car_count = 0x1a;
        count = 0x82;
        for (car = 0; car < 3; car++) {
            grid_slots[count] = cars[car].track_position;
            count++;
            grid_slots[count] = cars[car].x;
            count++;
            grid_slots[count] = cars[car].y;
            count++;
            grid_slots[count] = cars[car].heading;
            count++;
            grid_slots[count] = cars[car].lane_offset;
            count++;
        }
        count = 0;
        if (grid_slots[count] != 0) {
            for (car = 0; car < 3; car++) {
                cars[car].track_position = grid_slots[count];
                count++;
                cars[car].x = grid_slots[count];
                count++;
                cars[car].y = grid_slots[count];
                count++;
                cars[car].heading = grid_slots[count];
                count++;
                cars[car].lane_offset = grid_slots[count];
                count++;
            }
        }
        show_page(0);
        break;
    case 0xb:
        focus_car = 1;
        car_count = 3;
        count = 0;
        for (car = 0; car < 0x1a; car++) {
            grid_slots[count] = cars[car].track_position;
            count++;
            grid_slots[count] = cars[car].x;
            count++;
            grid_slots[count] = cars[car].y;
            count++;
            grid_slots[count] = cars[car].heading;
            count++;
            grid_slots[count] = cars[car].lane_offset;
            count++;
        }
        count = 0x82;
        if (grid_slots[count] != 0) {
            for (car = 0; car < 3; car++) {
                cars[car].track_position = grid_slots[count];
                count++;
                cars[car].x = grid_slots[count];
                count++;
                cars[car].y = grid_slots[count];
                count++;
                cars[car].heading = grid_slots[count];
                count++;
                cars[car].lane_offset = grid_slots[count];
                count++;
            }
        }
        break;
    case 0xc:
        cars[focus_car].x = mouse_x - 4;
        cars[focus_car].y = mouse_y - 4;
        track_position_2 = 2;
        unread = 0x3e7;
        for (; track_points > track_position_2; track_position_2 += 2) {
            if (track_path[track_position_2] - 2 <= cars[focus_car].x && track_path[track_position_2 + 1] - 2 <= cars[focus_car].y && cars[focus_car].x <= track_path[track_position_2] + 2 && track_path[track_position_2 + 1] + 2 >= cars[focus_car].y) {
                cars[focus_car].track_position = track_position_2;
                flag_a = 1;
                break;
            }
        }
        if (flag_a == 0) {
            show_page(0);
            return;
        }
        break;
    case 0xf:
        cars[focus_car].lane_offset--;
        flag_a = 1;
        break;
    case 0x10:
        cars[focus_car].lane_offset++;
        flag_a = 1;
        break;
    case 0x19:
        cars[focus_car].track_position = cars[focus_car].track_position - 4;
    case 0x1a:
        cars[focus_car].track_position = cars[focus_car].track_position + 2;
        cars[focus_car].x = track_path[cars[focus_car].track_position];
        cars[focus_car].y = track_path_y[cars[focus_car].track_position];
        flag_a = 1;
        break;
    case 8:
        save_or_load_grid(1);
        break;
    case 9:
        save_or_load_grid(2);
        break;
    case 0x12:
        save_or_load_grid(3);
        break;
    case 0x13:
        count = 0x82;
        for (car = 0; car < 3; car++) {
            grid_slots[count] = cars[car].track_position;
            count++;
            grid_slots[count] = cars[car].x;
            count++;
            grid_slots[count] = cars[car].y;
            count++;
            grid_slots[count] = cars[car].heading;
            count++;
            grid_slots[count] = cars[car].lane_offset;
            count++;
        }
        save_or_load_grid(4);
        break;
    }
    if (flag_a != 0) {
        cars[focus_car].x = track_path[cars[focus_car].track_position];
        cars[focus_car].y = track_path_y[cars[focus_car].track_position];
        place = point_beside_car(focus_car, cars[focus_car].lane_offset);
        cars[focus_car].x = place.x;
        cars[focus_car].y = place.y;
    }
    show_page(0);
}
