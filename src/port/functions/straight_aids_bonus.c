/* Replaces src/game/functions/straight_aids_bonus.c.
 *
 * Changed: the original reads the local variable car before it has a value. The seat takes its place, which is
 * what team_car asks for.
 */
#include "car.h"
#include "chassis.h"
#include "team.h"

extern unsigned char session_type;
extern int team_car();

int straight_aids_bonus(int team, int seat)
{
    int car;
    int i;
    int result;
    int driver_aids;

    driver_aids = chassis[team][seat].driver_aids;
    i = 0;
    result = 0;
    for (; i < 9; i++) {
        if ((driver_aids & 1 << (char)i) != 0) {
            switch (i) {
            case 2:
                result += teams[team].line_progress[i] / 0xa + 4;
                break;
            case 5:
                if ((driver_aids & 0x40) == 0) {
                    result += teams[team].line_progress[i] / 0xa;
                }
                break;
            case 6:
                result += teams[team].line_progress[i] / 0xa + 2;
                break;
            case 1:
                car = team_car(seat, team);
                if (session_type == 5 && cars[car].laps_since_pit == 1) {
                    result += teams[team].line_progress[i] / 0xa;
                }
                break;
            }
        }
    }
    return result;
}
