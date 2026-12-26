/* The race moves in steps, and race_step makes several of them before it draws the cars. The original called it ten times
 * a second. With smooth_race it is called more often and makes fewer steps each time, so the race takes as long as before.
 * The number of steps has always followed the slider of the player, so nothing in the race depends on it.
 */
#include "race_pace.h"

int race_is_fast;

int race_steps_due(int milliseconds, int wanted, int *rest)
{
    int steps;

    if (milliseconds < 0 || milliseconds > RACE_TICK) {
        milliseconds = RACE_TICK; /* the race stood still for a while; do not make up for it */
    }
    *rest += milliseconds * wanted;
    steps = *rest / RACE_TICK;
    *rest %= RACE_TICK;
    return steps;
}

int race_speed_for(int steps)
{
    return 3 + 2 * (steps < MOST_STEPS ? steps : MOST_STEPS);
}
