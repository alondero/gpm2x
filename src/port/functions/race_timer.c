/* Replaces src/game/functions/race_timer.c.
 *
 * Changed: with the option smooth_race the timer rings more often, and each time the race makes the steps that are due
 * by the clock. Fast forward asks for more of them. In a network game everything is as it was.
 */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "../../platform/options.h"
#include "../race_pace.h"

extern char has_baton;
extern unsigned int ticks_without_baton;
extern unsigned char baton_idle_steps;
extern unsigned int allocated_cars;
extern unsigned char race_speed;
extern unsigned short race_flags;
extern short race_view_on;
extern unsigned char race_timer_is_running;
extern unsigned char window_stack_depth;
int race_step(void);
int write_link_packet(unsigned char kind, int size);

/* Alone, the race follows the clock: see race_pace.c. */
static void step_by_clock(void)
{
    static unsigned int last_time;
    static int rest;
    unsigned int now = GetTickCount();
    int elapsed = option(OPTION_SMOOTH_RACE) ? (int)min(now - last_time, RACE_TICK) : RACE_TICK;
    int times = race_is_fast ? FAST_FORWARD : 1;
    unsigned char slider = race_speed;
    int steps;

    last_time = now;
    if (race_view_on != 0) {
        steps = race_steps_due(elapsed, max((slider - 3) >> 1, 1) * times, &rest);
        if (steps == 0) {
            return;
        }
        race_speed = race_speed_for(steps);
        race_step();
        if (race_speed == race_speed_for(steps)) { /* else it was changed on the way */
            race_speed = slider;
        }
        return;
    }
    /* Without the track, race_step chooses the number of steps itself. */
    for (steps = race_steps_due(elapsed, times, &rest); steps > 0 && allocated_cars != 0 && (race_flags & 0x100) != 0; steps--) {
        race_step();
    }
}

void race_timer(void)
{
    unsigned char unread;

    unread = window_stack_depth;
    if (race_timer_is_running != 0) {
    }
    else {
        if ((network.mode == 99) || (network.mode == 1)) {
            baton_idle_steps++;
            if ((7 < baton_idle_steps) && (has_baton != 0)) {
                baton_idle_steps = 0;
                ticks_without_baton = 0;
                write_link_packet(1, 0);
            }
        }
        race_timer_is_running = 1;
        if (allocated_cars != 0) {
            if (network.mode == 0 && (race_is_fast || option(OPTION_SMOOTH_RACE))) {
                step_by_clock();
            }
            else {
                race_step();
            }
        }
        race_timer_is_running = 0;
    }
}
