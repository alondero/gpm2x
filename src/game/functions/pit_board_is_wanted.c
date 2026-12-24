/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00518310.

#include "network_state.h"
#include "result.h"
#include "car.h"

extern unsigned char session_type;
extern short focus_car;
extern short race_view_on;
extern short two_cars_view_on;

int pit_board_is_wanted(int car)
{
    if (network.mode != 0 && network.player != 0) {
        if (*(short *)&((char *)&cars[0])[car * 0x606 + 0x24] != network.player) {
            return 0;
        }
    } else {
        if (*(short *)&((char *)&cars[0])[car * 0x606 + 0x1a] < 1) {
            return 0;
        }
        if ((session_type == 4 || session_type == 5) && *(short *)&((char *)&cars[0])[car * 0x606 + 0x1a] <= 1) {
            return 0;
        }
    }
    if (last_lap_times[car].time[MINUTES] < 1) {
        return 0;
    }
    if (focus_car != car || (*(short *)&((char *)&cars[0])[car * 0x606 + 0x74] & 0x200) != 0) {
        return 0;
    }
    if (race_view_on == 0 || *(short *)&((char *)&cars[0])[car * 0x606 + 6] == 0x8d) {
        return 0;
    }
    if (two_cars_view_on != 0) {
        return 0;
    }
    return 1;
}
