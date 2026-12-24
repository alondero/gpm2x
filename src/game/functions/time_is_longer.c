/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c32f0.


extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;

unsigned int
time_is_longer(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds,
    int other_fraction)
{
    if (other_hours < hours) {
        return 1;
    }
    else if (hours < other_hours) {
        return 0;
    }
    if (other_minutes < minutes) {
        return 1;
    }
    else if (minutes < other_minutes) {
        return 0;
    }
    if (other_seconds < seconds) {
        return 1;
    }
    else if (seconds < other_seconds) {
        return 0;
    }
    if (other_fraction < fraction) {
        return 1;
    }
    return 0;
}
