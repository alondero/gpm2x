/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a39e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "place.h"
#include "car.h"

extern unsigned short grid_slots[];
extern short track_path[];
extern unsigned short track_path_y[];
extern char file_name_buffer;
extern short track_number;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
unsigned int save_file(LPCSTR name, LPCCH buffer, UINT size);
int ask_file_name(void);
int show_page(unsigned int flags);
struct map_point point_beside_car(int car, int offset);
int sprintf();
int strcpy();

void save_or_load_grid(int choice)
{
    int this_dead_constant;
    int the_packed_index;
    char text_5[40];
    int the_unpack_index;
    int car_a;
    struct map_point unread_place;
    int the_count;

    car_a = 0;
    the_count = 3;
    the_packed_index = 0x82;
    this_dead_constant = 0x12;
    this_dead_constant = 0x104;
    sprintf(text_5, "tracks\\track%d.ttd", (int)track_number);
    if ((choice == 1) || (choice == 2)) {
        the_count = 0x1a;
        the_packed_index = 0;
    }
    the_unpack_index = the_packed_index;
    for (; car_a < the_count; car_a = car_a + 1) {
        unread_place = point_beside_car(car_a, (int)cars[car_a].lane_offset);
        grid_slots[the_packed_index] =
            cars[car_a].track_position;
        the_packed_index = the_packed_index + 1;
        grid_slots[the_packed_index] =
            cars[car_a].x;
        the_packed_index = the_packed_index + 1;
        grid_slots[the_packed_index] =
            cars[car_a].y;
        the_packed_index = the_packed_index + 1;
        grid_slots[the_packed_index] =
            cars[car_a].heading;
        the_packed_index = the_packed_index + 1;
        grid_slots[the_packed_index] =
            cars[car_a].lane_offset;
        the_packed_index = the_packed_index + 1;
    }
    strcpy(&file_name_buffer, text_5);
    ask_file_name(0);
    if ((choice == 2) || (choice == 4)) {
        save_file(&file_name_buffer, &grid_slots, 0x140);
    }
    else {
        load_file(&file_name_buffer, &grid_slots, 0x140);
    }
    if ((choice == 1) || (choice == 3)) {
        for (car_a = 0; car_a < the_count; car_a = car_a + 1) {
            cars[car_a].track_position =
                grid_slots[the_unpack_index];
            the_unpack_index = the_unpack_index + 1;
            cars[car_a].x =
                track_path[cars[car_a].track_position];
            cars[car_a].y =
                track_path_y[cars[car_a].track_position];
            the_unpack_index = the_unpack_index + 2;
            cars[car_a].heading =
                grid_slots[the_unpack_index];
            the_unpack_index = the_unpack_index + 1;
            cars[car_a].lane_offset =
                grid_slots[the_unpack_index];
            the_unpack_index = the_unpack_index + 1;
        }
    }
    show_page(0);
}
