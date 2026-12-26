/* Replaces src/game/functions/begin_session.c.
 *
 * Changed: every session starts at normal speed, with fast forward off.
 */
#include "network_state.h"
#include "car.h"
#include "track.h"
#include "settings.h"
#include "../race_pace.h"

extern unsigned short race_screen;
extern unsigned short page_context;
extern unsigned short first_finisher;
extern unsigned char session_was_begun_early;
extern short qualifying_is_over;
extern unsigned char grid_is_set;
extern unsigned short laps_to_run;
extern unsigned char car_setup_kept;
extern short car_count;
extern unsigned char session_type;
extern unsigned short race_flags;
extern unsigned char grid_page_was_shown;
extern int page_choice_1;
int prepare_session();
int set_grid_from_qualifying();
int line_up_grid();
int show_qualifying_times_page();
int stop_waiting_cursor();
int set_session_started();
int show_start_lights_page();
int show_race_list_page();
int clear_stalled_cars();
int set_start_fuel();

void begin_session(int restored)
{
    int car;

    race_is_fast = 0;
    stop_waiting_cursor();
    qualifying_is_over = 0;
    set_session_started(0);
    race_flags = 0;
    laps_to_run = ((race_flags & 8) != 0 || session_type != 5) ? 3 : session_track.laps;
    if (restored != 0 && session_type >= 4) {
        grid_is_set = 1;
    }
    if (network.mode != 0) {
    } else {
        set_start_fuel(restored);
    }
    session_was_begun_early = 0;
    if (session_type == 4) {
        laps_to_run = 1;
    }
    if (session_type != 5) {
        clear_stalled_cars();
    }
    if (session_type - 1 == 2 && qualifying_is_over == 0) {
        if (0) {
            set_grid_from_qualifying();
            show_qualifying_times_page(0);
        }
    } else if (session_type == 5 || session_type == 4) {
        line_up_grid();
    } else {
        car_count = 0;
    }
    if (session_type == 1) {
        grid_page_was_shown = 0;
        car_setup_kept = 0;
        first_finisher = 0xffff;
    }
    if (session_type < 4) {
        for (car = 0; car < car_count; car++) {
            cars[car].orders = 0;
        }
    }
    if (((settings.stages_to_play >> 2) & 1) != 0 &&
        session_type == 4 &&
        grid_page_was_shown == 0 &&
        (((settings.stages_to_play >> 4) & 1) != 0 ||
        ((settings.stages_to_play >> 3) & 1) != 0)) {
        car_setup_kept = 1;
        session_type--;
        prepare_session();
        session_type++;
        grid_page_was_shown = 1;
        page_context = 0;
        page_choice_1 = 0xc;
        session_was_begun_early = 1;
        race_screen = 4;
        show_race_list_page();
    } else {
        prepare_session();
        show_start_lights_page();
    }
}
