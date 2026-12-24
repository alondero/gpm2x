/* Replaces src/game/functions/race_strength.c.
 *
 * Changed: the original reads the local variable condition_m before it has a value. It starts as 100 here, a part
 * in perfect condition, since the loop looks for the worst part.
 */
#include "team.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern unsigned char season_number;
extern char target_weather;
extern double sqrt();
extern int part_can_fail();

int race_strength(int car)
{
    int condition;
    int the_result;
    int other_team;
    double root_j;
    int driver_2;
    int i;
    int condition_m = 100;

    driver_2 = cars[car].driver;
    other_team = cars[car].team;
    the_result = 0;
    if (driver_2 == -1) {
        return 0;
    }
    the_result += drivers[driver_2].quickness * 2;
    the_result += drivers[driver_2].experience;
    the_result += drivers[driver_2].stamina - 2;
    the_result += drivers[driver_2].intelligence / 2;
    the_result += drivers[driver_2].reliability / 2;
    if (target_weather >= 2) {
        the_result += drivers[driver_2].wet_weather * 2;
    }
    root_j = (double)(9 - teams[other_team].quality);
    root_j = root_j * root_j * root_j;
    root_j = sqrt(root_j);
    the_result += (int)root_j;
    if (chassis[other_team][cars[car].seat].season_built < season_number) {
        the_result -= 0x32;
    }
    if (teams[other_team].control == 1) {
        for (i = 0; i < 0x13; i++) {
            if (part_can_fail(other_team, car, i) != 0) {
                condition = chassis[other_team][car].condition[i];
                if (condition < condition_m) {
                    condition_m = condition;
                }
            }
        }
        if (condition_m < 5) {
            the_result = 0;
        }
        else {
            if (condition_m < 0x28) {
                the_result -= 0x14;
            }
        }
    }
    if (the_result > 0x37) {
        the_result = 0x32;
    }
    return the_result;
}
