/* Replaces src/game/functions/find_free_driver.c.
 *
 * Changed: the original has no return here and gave back what was left in the register eax: the team of the last
 * driver, when no driver is free.
 */
#include "driver.h"

extern int driver_has_next_contract();

int find_free_driver(void)
{
    int the_driver;

    for (the_driver = 0; the_driver < 0x4e; the_driver++) {
        if (drivers[the_driver].team == 0xe && driver_has_next_contract(the_driver) == 0) {
            return the_driver;
        }
    }
    for (the_driver = 0; the_driver < 0x4e; the_driver++) {
        if (drivers[the_driver].team == 0xe) {
            return the_driver;
        }
    }
    return drivers[0x4d].team;
}
