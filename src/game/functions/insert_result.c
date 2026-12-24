/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00522e30.

#include "result.h"

extern int finisher_is_ahead();
extern int append_result();
extern int memcpy();

int insert_result(struct finisher_list *times, struct finisher *result)
{
    int k;
    int goes_first_4;
    int j;
    int this_flag;

    k = 0;
    this_flag = 0;
    if (times->count == 0) {
        append_result(times, result);
    }
    else {
        times->rows[times->count].laps = result->laps;
        times->rows[times->count].hours = 0x270f;
        for (; times->count >= k; k++) {
            if ((times->rows[k].laps == result->laps && finisher_is_ahead(result, &times->rows[k]) != 0) || times->rows[k].laps < result->laps) {
                goes_first_4 = 1;
            }
            else {
                goes_first_4 = 0;
            }
            if (times == &fastest_pit_times) {
                goes_first_4 = finisher_is_ahead(result, &times->rows[k]);
            }
            if (goes_first_4 != 0) {
                for (j = times->count; j >= k; j--) {
                    memcpy(&times->rows[j + 1], &times->rows[j], sizeof(struct finisher));
                }
                memcpy(&times->rows[k], result, sizeof(struct finisher));
                if (times == &qualifying_times) {
                    times->rows[k].unread_10 = 1;
                }
                times->count++;
                break;
            }
            else {
                if (times->rows[k].driver == result->driver) {
                    return 0;
                }
            }
        }
    }
    for (k = 0; times->count > k; k++) {
        if (times->rows[k].driver == result->driver) {
            if (this_flag == 0) {
                this_flag = 1;
            }
            else {
                for (j = k; times->count > j; j++) {
                    memcpy(&times->rows[j], &times->rows[j + 1], sizeof(struct finisher));
                }
                times->count--;
                break;
            }
        }
    }
    return 1;
}
