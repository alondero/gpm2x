/* What the race and the pages behind it both show of one car (race_parts.c). */
#ifndef GPM2X_UI_RACE_PARTS_H
#define GPM2X_UI_RACE_PARTS_H

#include "kit.h"

/* All lap times, in as many columns as fit; the newest laps when the area has no room for all. */
void lap_times_of(struct area area, int car);
/* How it runs: tyres, engine, gearbox and the wear of every part. */
void condition_of(struct area area, int car);

#endif
