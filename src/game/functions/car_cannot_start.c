/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00489540.

#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

unsigned int car_cannot_start(int car)
{
    if (!((((((teams[cars[car].team].absent == 0) &&
        (teams[cars[car].team].control != 2)) &&
        (cars[car].driver != -1)) &&
        ((((cars[car].seat != 2 ||
        (cars[car - 2].status >= STATUS_NOT_RUNNING)) ||
        (cars[car - 1].status >= STATUS_NOT_RUNNING)) &&
        ((drivers[cars[car].driver].absence_races == 0 &&
        (chassis[cars[car].team][(unsigned int)cars[car].seat].season_built != -1)))))) &&
        (chassis[cars[car].team][(unsigned int)cars[car].seat].engine_fitted != 0)))) {
        return 0;
    } else {
        return 1;
    }
}
