/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050c410.

#include "car.h"
#include "team.h"

extern short car_count;
extern unsigned char session_type;
unsigned int compound_for_weather(void);
int send_out_session_cars(void);
int fit_new_tyres(int car, int compound, int wear_in);

void fit_session_tyres(void)
{
    int this_car;
    int other_tyre_set_2;
    int the_count;
    int this_tyre_set;

    this_car = 0;
    if (session_type == 2) {
        send_out_session_cars();
    }
    else if (session_type != 4) {
        for (this_car = 0; this_car < (car_count+0); this_car = this_car + 1) {
            if ((cars[this_car].status < STATUS_NOT_RUNNING) &&
                (teams[cars[this_car].team].control == 1)) {
                the_count = 0;
                for (this_tyre_set = 0; this_tyre_set < 8; this_tyre_set = this_tyre_set + 1) {
                    if ((cars[this_car].tyres[this_tyre_set].compound != 0) &&
                        (cars[this_car].tyres[this_tyre_set].condition < 100)) {
                        the_count = the_count + 1;
                    }
                }
                if (the_count < 4) {
                    other_tyre_set_2 = cars[this_car].tyre_set;
                    if ((compound_for_weather() != 6) && ((session_type == 2 || (session_type == 3)))) {
                        fit_new_tyres(this_car, 9, 1);
                    }
                    cars[this_car].tyre_set = other_tyre_set_2;
                }
            }
        }
    }
}
