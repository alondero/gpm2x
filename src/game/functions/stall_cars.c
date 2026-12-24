/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051eff0.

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
#include "message_type.h"

extern unsigned int car_is_stalled_on_grid;
extern unsigned int stalled_grid_car;
extern short grid_slots[];
extern unsigned char car_has_stalled[];
extern short race_view_on;
extern unsigned char session_type;
extern unsigned char text_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned char * driver_name(int driver);
int restore_area(int x, int y, int width, int height);
int play_commentary(int kind, unsigned int flags, int phrase, int value_1, int value_2, int value_3, int value_4);
int put_car_in_pit(int car, int team);
int report_incident(unsigned int incident, int car, int other_car);
int show_network_message(unsigned int handle, unsigned int text, unsigned int title, unsigned int flags);
int send_race_text(unsigned char kind, unsigned int target, unsigned int unused_window, char *first, char *second, unsigned char extra);
int rand();
int sprintf();

void stall_cars(void)
{
    int counter_9;
    char text_9[100];
    int flag_2;
    int car;
    int the_random;

    flag_2 = 0;
    for (car = 0; car < 0x27; car = car + 1) {
        if (cars[car].status >= STATUS_NOT_RUNNING) continue;
        if (cars[car].state == CAR_FINISHED) continue;
        if (cars[car].state == CAR_OUT) continue;
        if (cars[car].state == CAR_IN_GARAGE) continue;
        if (cars[car].state == CAR_IN_PIT) continue;
        if (cars[car].state == CAR_ON_GRID) continue;
        if (cars[car].state == CAR_NOT_IN_SESSION) continue;
        the_random = ((int)drivers[cars[car].driver].experience * 0x23 + 0x1a) * rand() / 0x7fff;
        if ((the_random == 0) && (!flag_2)) {
            if (session_type == 5) {
                cars[car].state = CAR_STALLED;
                sprintf(text_9, load_text(0x2345), driver_name((int)cars[car].driver));
                race_times[car].driver =
                    cars[car].driver;
                race_times[car].team =
                    cars[car].team;
                race_times[car].laps =
                    (unsigned short)cars[car].lap;
                play_commentary(0x40, 0, 1, (int)drivers[cars[car].driver].id
                    , 0, 0, 0);
            }
            else if (session_type == 4) {
                car_is_stalled_on_grid = 1;
                stalled_grid_car = car;
                car_has_stalled[car] = 1;
                cars[car].state = CAR_ON_GRID;
                counter_9 = 0x82;
                cars[car].track_position = grid_slots[counter_9];
                counter_9 = counter_9 + 1;
                restore_area((int)cars[car].x,
                    (int)cars[car].y, 8, 8);
                put_car_in_pit(car, 10);
                sprintf(text_9, load_text(0x2346), driver_name((int)cars[car].driver));
            }
            report_incident(0xc, car, 0xffffffff);
            if (network.mode != 0) {
                send_race_text(1, TO_EVERYONE, main_window, text_9, load_text(0x2347), 0);
            }
            else if (race_view_on != 0) {
                show_network_message(main_window, text_9, load_text(0x2347), 0);
            }
            flag_2 = 1;
        }
    }
}
