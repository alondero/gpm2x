/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00522750.

#include "car.h"
#include "lap.h"

extern int time_is_faster();
extern int last_split_passed();
extern int split_time();
extern int memcpy();

struct lap_time gap_between_cars(int car, int other_car)
{
    struct lap_time this_gap;
    int this_split;
    int split_8;
    struct lap_time *own_split;
    struct lap_time *other_split_9;

    this_split = last_split_passed(car);
    if (other_car == car) {
        own_split = split_time(car, this_split);
        memcpy((int)&this_gap, own_split, 0xc);
        this_gap.lap = 0;
        this_gap.is_clean = 1;
    }
    else {
        split_8 = last_split_passed(other_car);
        if (this_split == -1 || (split_8 < this_split && cars[car].lap == cars[other_car].lap) || (split_8 > this_split && cars[car].lap - 1 == cars[other_car].lap) || cars[car].lap - 1 > cars[other_car].lap) {
            this_gap.lap = 0xffff;
        }
        else {
            own_split = split_time(car, this_split);
            other_split_9 = split_time(other_car, this_split);
            if (other_split_9->lap == -1 || (other_split_9->lap) != own_split->lap) {
                this_gap.lap = 0xffff;
            }
            else {
                if (time_is_faster(own_split->hours, own_split->minutes, own_split->seconds, own_split->fraction, other_split_9->hours, other_split_9->minutes, other_split_9->seconds, other_split_9->fraction) != 0) {
                    this_gap.is_clean = 1;
                    this_gap.hours = other_split_9->hours - own_split->hours;
                    this_gap.minutes = other_split_9->minutes - own_split->minutes;
                    this_gap.seconds = other_split_9->seconds - own_split->seconds;
                    this_gap.fraction = other_split_9->fraction - own_split->fraction;
                }
                else {
                    this_gap.is_clean = 0;
                    this_gap.hours = own_split->hours - other_split_9->hours;
                    this_gap.minutes = own_split->minutes - other_split_9->minutes;
                    this_gap.seconds = own_split->seconds - other_split_9->seconds;
                    this_gap.fraction = own_split->fraction - other_split_9->fraction;
                }
                while (this_gap.fraction < 0) {
                    this_gap.fraction = this_gap.fraction + 0x3e8;
                    if (this_gap.seconds != 0) {
                        this_gap.seconds--;
                    }
                }
                while (this_gap.seconds < 0) {
                    this_gap.seconds = this_gap.seconds + 0x3c;
                    if (this_gap.minutes != 0) {
                        this_gap.minutes--;
                    }
                }
                while (this_gap.minutes < 0) {
                    this_gap.minutes = this_gap.minutes + 0x3c;
                    if (this_gap.hours != 0) {
                        this_gap.hours--;
                    }
                }
                this_gap.lap = 0;
            }
        }
    }
    return this_gap;
}
