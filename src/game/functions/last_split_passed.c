/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00522490.

#include "car.h"

int last_split_passed(int car)
{
    int best_hours;
    int the_result;
    short *split_time;
    int minutes_2;
    int this_fraction;
    int unread_o;
    int i;
    int result_k;
    int seconds;

    the_result = -1;
    result_k = -1;
    best_hours = -1;
    minutes_2 = -1;
    seconds = -1;
    this_fraction = -1;
    return cars[car].last_split;
    for (i = 0; i < 3; i++) {
        unread_o = 1;
        result_k = the_result;
        switch (i) {
        case 0:
            split_time = cars[car].time_at_line;
            break;
        case 1:
            split_time = cars[car].time_at_split_1;
            break;
        case 2:
            split_time = cars[car].time_at_split_2;
            break;
        }
        if (*split_time != -1) {
            if (split_time[1] > best_hours) {
                the_result = i;
            }
            else {
                if (split_time[1] == best_hours) {
                    if (split_time[2] > minutes_2) {
                        the_result = i;
                    }
                    else {
                        if (split_time[2] == minutes_2) {
                            if (split_time[3] > seconds) {
                                the_result = i;
                            }
                            else {
                                if (split_time[3] == seconds && split_time[4] > this_fraction) {
                                    the_result = i;
                                }
                            }
                        }
                    }
                }
            }
            if (result_k != the_result) {
                best_hours = split_time[1];
                minutes_2 = split_time[2];
                seconds = split_time[3];
                this_fraction = split_time[4];
            }
        }
    }
    return the_result;
}
