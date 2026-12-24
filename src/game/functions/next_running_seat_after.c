/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050bb50.

int next_running_seat();

int next_running_seat_after(int team, int seat)
{
    int seat_index;
    int this_seat;
    int i;

    i = 0;
    this_seat = seat;
    for (; i < 3; i++) {
        if (seat == 2) {
            seat = 0;
        } else {
            seat++;
        }
        seat_index = next_running_seat(team, seat);
        seat = seat_index;
        if (this_seat != seat_index) {
            break;
        }
    }
    return seat;
}
