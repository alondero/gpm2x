/* Replaces src/game/functions/start_race_clock.c.
 *
 * Changed: with the option smooth_race the timer of the race rings 40 times a second instead of 10. race_timer makes
 * correspondingly fewer steps, counted from here.
 */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "../../platform/options.h"
#include "../race_pace.h"

#define b (((unsigned int)(a) << 8) | (unsigned char)(b))

extern unsigned int race_clock_stopped;
extern short first_finisher;
extern unsigned int next_commentary_place;
extern char baton_idle_steps;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char session_started;
extern unsigned int race_clock_needs_start;
int start_page_timer(unsigned int callback, unsigned int rate);
int draw_race_buttons(unsigned int unused_button, int redraw);
int race_timer(void);
int update_positions(void);
int set_session_started(int started);
int stall_cars(void);
int return_stalled_car(void);

void start_race_clock(void)
{
    race_pace_start(GetTickCount());
    race_clock_needs_start = 0;
    race_clock_stopped = 1;
    if ((network.mode != 0) && (network.player != 0)) {
    }
    else {
        if (session_type == 5) {
            update_positions();
            if (session_started == 0) {
                return_stalled_car();
                stall_cars();
                first_finisher = 0xffff;
                next_commentary_place = 0;
            }
        }
        if ((session_type == 4) && (session_started == 0)) {
            next_commentary_place = 0;
            stall_cars();
        }
        if ((session_type == 2) && (session_started == 0)) {
            next_commentary_place = 0;
        }
        baton_idle_steps = 0;
    }
    set_session_started(1);
    race_flags = race_flags | 0x100;
    race_flags = race_flags | 0x200;
    if ((network.mode != 0) && ((race_flags & 8) == 0)) {
        if (network.player == 0) {
            if ((network.mode == 99) || (network.mode == 1)) {
                start_page_timer((void *)race_timer, 4);
            }
            else {
                start_page_timer((void *)race_timer, 5);
            }
        }
        else {
        }
    }
    else {
        start_page_timer((void *)race_timer, network.mode == 0 && option(OPTION_SMOOTH_RACE) ? SMOOTH_RATE : 10);
    }
    draw_race_buttons(0, 1);
}
