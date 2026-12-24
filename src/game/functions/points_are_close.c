/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00403710.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int larger_distance;

int points_are_close(int x, int y, int other_x, int other_y, int distance)
{
    if (other_x < x) {
        x -= other_x;
    } else {
        x = other_x - x;
    }
    if (other_y < y) {
        y -= other_y;
    } else {
        y = other_y - y;
    }
    larger_distance = x;
    if (y > x) {
        larger_distance = y;
    }
    if (distance < x) {
        return 0;
    }
    if (distance < y) {
        return 0;
    }
    return 1;
}
