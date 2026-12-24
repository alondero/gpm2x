/* Replaces src/game/functions/setup_is_extreme.c.
 *
 * Changed: the original has no return here and gave back what was left in the register eax: the tyre pressure. The
 * only caller asks whether the result is 1, which that pressure never is.
 */
#include "car.h"
#include "chassis.h"

extern unsigned char session_type;

char setup_is_extreme(int car)
{
    int value;

    if (session_type == 4) {
        return 0;
    }
    if (chassis[cars[car].team][cars[car].seat].brake_balance > 0x50) {
        return 1;
    }
    if (chassis[cars[car].team][cars[car].seat].brake_balance < 0x1e) {
        return 1;
    }
    value = chassis[cars[car].team][cars[car].seat].tyre_pressure;
    if (value < -0x5a) {
        value = 0xb4;
    }
    if (value < 0) {
        value = 0;
    }
    if (value < 0xa) {
        return 1;
    }
    if (value > 0xaa) {
        return 1;
    }
    return 0;
}
