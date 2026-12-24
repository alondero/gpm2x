/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a2340.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "place.h"
#include "text.h"
#include "car.h"

extern unsigned short grid_slots[];
extern short car_count;
extern short track_points;
extern short track_path[];
extern short track_path_y[];
extern char text_buffer[];
extern int control_pictures;
extern int page_button_pictures;
extern int main_window;
extern int app_instance;
extern char page_background;
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
struct map_point point_beside_car(int car, int offset);
int draw_grid_editor_page(void);
int grid_editor_page_action(void);
int load_race_pictures(void);

void show_grid_editor_page(void)
{
    int this_count;
    unsigned int car;
    struct map_point beside;

    car = 0;
    control_pictures = page_button_pictures;
    load_race_pictures();
    page_background = 0;
    track_points = track_path[0] * 2;
    if (MessageBoxA(main_window, load_text(0x1c09), "", 4) == 6) {
        for (; (int)car < 0x1a; car = car + 1) {
            cars[car].track_position = track_points - ((int)car * 0xc + 2);
            cars[car].x =
                track_path[cars[car].track_position] - 4;
            cars[car].y =
                track_path_y[cars[car].track_position] - 0xd;
            cars[car].heading = 4;
            if ((car & 1) != 0) {
                cars[car].lane_offset = 4;
                cars[car].lane_target = 4;
            }
            else {
                cars[car].lane_offset = 0xfffc;
                cars[car].lane_target = 0xfffc;
            }
            beside = point_beside_car(car, (int)cars[car].lane_target);
            cars[car].x = beside.x;
            cars[car].y = beside.y;
        }
    }
    else {
        this_count = 0;
        for (; (int)car < (int)car_count; car = car + 1) {
            cars[car].track_position =
                grid_slots[this_count];
            this_count = this_count + 1;
            cars[car].x =
                grid_slots[this_count];
            this_count = this_count + 1;
            cars[car].y =
                grid_slots[this_count];
            this_count = this_count + 1;
            cars[car].heading =
                grid_slots[this_count];
            this_count = this_count + 1;
            cars[car].lane_target =
                grid_slots[this_count];
            this_count = this_count + 1;
            cars[car].lane_offset =
                cars[car].lane_target;
        }
        this_count = 0x82;
        for (; (int)car < 3; car = car + 1) {
            cars[car].track_position =
                grid_slots[this_count];
            this_count = this_count + 1;
            cars[car].x =
                grid_slots[this_count];
            this_count = this_count + 1;
            cars[car].y =
                grid_slots[this_count];
            this_count = this_count + 1;
            cars[car].heading =
                grid_slots[this_count];
            this_count = this_count + 1;
            cars[car].lane_target =
                grid_slots[this_count];
            this_count = this_count + 1;
            cars[car].lane_offset =
                cars[car].lane_target;
        }
    }
    car_count = 0x27;
    open_page(draw_grid_editor_page, grid_editor_page_action, no_key_action);
    add_control(3, "", 0x1ce, 0x18e, 0, 0x70, 0, 5, 0);
    add_control(4, "", 400, 0x5a, 2, 0x4025, 3, 0, 0x10);
    add_control(5, "", 0x1ae, 0x5a, 2, 0x4027, 3, 0, 8);
    add_control(6, "", 500, 0x5a, 2, 0x4026, 3, 0, 0x10);
    add_control(7, "", 0x212, 0x5a, 2, 0x4028, 3, 0, 8);
    add_control(8, load_text(0x1174), 0xdc, 0x36, 2, 0x6c, 1, 0, 0);
    add_control(9, load_text(0x1175), 0x122, 0x36, 2, 0x73, 1, 0, 0);
    add_control(0x12, load_text(0x1174), 0xdc, 0xe, 2, 0x6c, 1, 0, 0);
    add_control(0x13, load_text(0x1175), 0x122, 0xe, 2, 0x73, 1, 0, 0);
    add_control(10, load_text(0x1c0a), 0x3c, 0x37, 2, 0x72, 3, 0, 0);
    add_control(0xb, load_text(0x1c0b), 0x168, 0xf, 2, 0x70, 3, 0, 0);
    add_press_hotspot(999, 0, 0, 6, 4);
    add_control(0xf, "", 500, 0x3c, 2, 0x2d, 3, 0, 0x10);
    add_control(0x10, "", 0x212, 0x3c, 2, 0x3d, 3, 0, 8);
    add_control(0x19, "", 400, 0x3c, 2, 0x71, 3, 0, 0x10);
    add_control(0x1a, "", 0x1ae, 0x3c, 2, 0x77, 3, 0, 8);
    add_press_hotspot(0xc, 0, 0, 0x280, 0x1e0);
    show_page(0);
}
