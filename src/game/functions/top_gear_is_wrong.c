/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e2760.

#include "chassis.h"
#include "track.h"



extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;

int top_gear_is_wrong(int first, int second)
{
    int i;
    int gear_ratio;
    int gears_2;
    int result_2;

    i = 0;
    gears_2 = 0x64 / ((int)chassis[first][second].gears - 1);
    result_2 = 0;
    gear_ratio = (int)chassis[first][second].gear_ratio[(int)chassis[first][second].gears - 2];
    if ((int)current_track.wing_angle < 0x20)
    {
        if (gear_ratio < 0x65 || gear_ratio > 0x69)
        {
            result_2 = 1;
        }
    }
    else if ((int)current_track.wing_angle > 0x3c)
    {
        if (gear_ratio < 0x5b || gear_ratio > 0x5f)
        {
            result_2 = 1;
        }
    }
    else
    {
        if (gear_ratio < 0x60 || gear_ratio > 0x64)
        {
            result_2 = 1;
        }
    }
    if (gear_ratio < 0x59)
    {
        result_2 = 5;
    }
    gear_ratio = (int)chassis[first][second].gear_ratio[0];
    if (gear_ratio > 0x14)
    {
        result_2 = 7;
    }
    gears_2 = gears_2 * 130 / 100;
    for (; (int)chassis[first][second].gears - 2 > i; i = i + 1)
    {
        gear_ratio = (int)chassis[first][second].gear_ratio[i + 1] -
            (int)chassis[first][second].gear_ratio[i];
        if (gear_ratio > gears_2)
        {
            result_2 += 2;
        }
    }
    return result_2;
}
