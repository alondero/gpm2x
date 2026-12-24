/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* What one player's computer tells the others about a car or the session (MSG_CAR_ACTION).
 *
 * send_car_action (0x005329d0) sends a car, one of these numbers and up to four values; run_race_action (0x00532e50)
 * does the same thing at the other end. The number also says who gets it: below ACTION_FROM_HOST a guest tells the
 * host, from there on the host tells the guests, and from ACTION_TO_OTHERS on any player tells everyone else.
 *
 * These are macros, because an enum takes room in the compiler's symbol table and moves the order of operands.
 */
#ifndef RACE_ACTION_H
#define RACE_ACTION_H

/* From a guest to the host */
#define ACTION_PACE 1                   /* the sliders of the race page send ACTION_PACE + slider */
#define ACTION_FUEL_MIX 2
#define ACTION_TYRE_USE 3
#define ACTION_ORDERS 4                 /* orders, pace, fuel_mix and tyre_use */
#define ACTION_PIT_REQUEST 5
#define ACTION_FIT_PART 6               /* component, part */
#define ACTION_CAR_SETUP 7              /* a whole setup (send_car_setup) */
#define ACTION_POSITION 8               /* nothing sends it */
#define ACTION_DRIVER_AIDS 9
#define ACTION_SHOW_PIT_STOPS 0x0a      /* stops the race clock and sends the pit stops page */
#define ACTION_PIT_LAPS 0x0b            /* pit_lap[0] to pit_lap[3] */
#define ACTION_WATCH_LAP_TIMES 0x0c     /* window, player: sets the player's bit in lap_time_watchers[window] */
#define ACTION_STOP_WATCHING 0x0e       /* the same, clears the bit */
#define ACTION_FOCUS_CAR 0x0f           /* the car that player looks at */

/* From the host to the guests */
#define ACTION_FROM_HOST 100
#define ACTION_LEADER_LAP 0x65
#define ACTION_WEATHER 0x66             /* target_weather, weather_now */
#define ACTION_TEAMS_RUN 0x67           /* teams_run, teams_to_run_count */
#define ACTION_SESSION_STARTED 0x68     /* nothing sends it */
#define ACTION_LAP_DONE 0x69            /* fuel_laps, lap and tyre condition after a lap */
#define ACTION_SPEED_SAMPLE 0x6a        /* sample_count, best_speed, lap_speed, track_position */
#define ACTION_LAST_LAP 0x6b            /* position and time of the last lap */
#define ACTION_STAGES 0x6c              /* stages_to_play, session_type */
#define ACTION_RACE_SPEED 0x6d          /* race_page_key and race_page_action */
#define ACTION_INCIDENT 0x6e            /* nothing sends it: report_incident sends ACTION_TWO_CARS_MESSAGE */
#define ACTION_TWO_CARS_MESSAGE 0x6f
#define ACTION_CAR_STATE 0x70           /* state, status */
#define ACTION_STAGES_AND_DRAW 0x72     /* as ACTION_STAGES, and draws the phases of the race */
#define ACTION_START_LIGHTS 0x73
#define ACTION_PIT_REQUEST_DONE 0x74

/* To everyone else, outside a race */
#define ACTION_TO_OTHERS 200
#define ACTION_FIT_PART_IN_GARAGE 0xc9  /* as ACTION_FIT_PART, for a car number that is team * 3 + seat */
#define ACTION_DRIVER_AIDS_IN_GARAGE 0xca

#endif
