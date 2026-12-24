/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005226a0.

#include "car.h"

int split_time(int record, int part)
{
    int result;

    switch (part) {
    case 0:
        result = (int)((int)cars[record].time_at_line);
        break;
    case 1:
        result = (int)((int)cars[record].time_at_split_1);
        break;
    case 2:
        result = (int)((int)cars[record].time_at_split_2);
        break;
    }
    return result;
}
