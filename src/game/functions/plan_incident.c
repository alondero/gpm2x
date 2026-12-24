/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051f7e0.

#include "car.h"

extern unsigned char car_incident[];
extern short track_points;
extern unsigned char session_type;
int rand();
void report_car_incident();

void plan_incident(int car, int incident)
{
    if (session_type == 4 || cars[car].state == CAR_IN_PIT_LANE) {
        return;
    }
    cars[car].incident_point =
        rand() * (track_points - 4) / 0x7fff + 2;
    cars[car].pit_wish = 0x64;
    car_incident[car] = incident;
    report_car_incident(car, car, 0x68, 0);
}
