/* How many steps of the race are due when the timer rings (race_pace.c). */
#ifndef GPM2X_RACE_PACE_H
#define GPM2X_RACE_PACE_H

#define RACE_TICK 100     /* milliseconds between two calls of race_step in the original */
#define SMOOTH_RATE 40    /* calls a second with the option smooth_race */
#define FAST_FORWARD 4    /* times */
#define MOST_STEPS 126    /* race_speed is one byte */

extern int race_is_fast;

/* The clock of the race starts, again or for the first time, and what happened before it does not count. */
void race_pace_start(unsigned int now);
/* Milliseconds since the last call or the start. */
int race_pace_elapsed(unsigned int now);
extern int race_pace_rest;

/* wanted steps for each RACE_TICK. *rest carries what is left over from one call to the next. */
int race_steps_due(int milliseconds, int wanted, int *rest);
/* race_step makes (race_speed - 3) / 2 steps. */
int race_speed_for(int steps);

#endif
