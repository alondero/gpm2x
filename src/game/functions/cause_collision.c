/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051ed70.

#include "car.h"
#include "driver.h"

extern unsigned char car_incident[];
int report_car_incident(int car, unsigned int other_car, unsigned int incident, int component);
int rand();

void cause_collision(int car, int other_car)
{
    if (drivers[cars[other_car].driver].experience + 2 < (rand() * 7) / 0x7fff) {
        cars[other_car].state = CAR_OFF_TRACK;
        cars[other_car].spin_ticks = 0;
        cars[other_car].lane_offset =
            cars[other_car].heading;
        car_incident[other_car] = ((rand() * 3) / 0x7fff) + '\n';
        report_car_incident(other_car, other_car, 0x67, 0);
        if ((rand() * 2) / 0x7fff == 0) {
            cars[car].spin_ticks = 0;
            cars[car].state = CAR_OFF_TRACK;
            cars[car].lane_offset =
                cars[car].heading;
            car_incident[car] = ((rand() * 3) / 0x7fff) + '\n';
            report_car_incident(car, car, 0x67, 0);
        }
    }
}
