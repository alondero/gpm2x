/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004035a0.

int rand();

int random_below(int limit)
{
    int the_roll;
    int range;

    range = 0x7fff;
    the_roll = 0;
    if (limit < 2) {
        return 0;
    }
    range++;
    if (range < 1) {
        return 0;
    }
    the_roll = rand();
    range = the_roll * limit / range;
    the_roll = range;
    if (the_roll < 0) {
        return 0;
    }
    if (the_roll >= limit) {
        return 0;
    }
    return the_roll;
}
