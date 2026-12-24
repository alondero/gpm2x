/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00524aa0.

#include "course.h"

int find_course_point(int x, int y)
{
    int n;
    int m;
    int k;
    struct course_point *next_point;
    int points;

    points = (int)course.point_count;
    next_point = course.points;
    for (m = 0; points > m; m = m + 1) {
        if ((next_point->x == x) && (next_point->y == y)) {
            return m;
        }
        next_point = next_point + 1;
    }
    next_point = course.points;
    for (m = 0; points > m; m = m + 1) {
        for (n = -1; n < 2; n = n + 1) {
            for (k = -1; k < 2; k = k + 1) {
                if ((((int)next_point->x+0x40000000-0x40000000) == n + x) && ((int)next_point->y == k + y)) {
                    return m;
                }
            }
        }
        next_point = next_point + 1;
    }
    next_point = course.points;
    for (m = 0; points > m; m = m + 1) {
        for (n = -4; n < 6; n = n + 1) {
            for (k = -4; k < 6; k = k + 1) {
                if ((((int)next_point->x+0x40000000-0x40000000) == n + x) && ((int)next_point->y == k + y)) {
                    return m;
                }
            }
        }
        next_point = next_point + 1;
    }
    next_point = course.points;
    for (m = 0; points > m; m = m + 1) {
        for (n = -0xe; n < 0x10; n = n + 1) {
            for (k = -0xe; k < 0x10; k = k + 1) {
                if ((((int)next_point->x+0x40000000-0x40000000) == n + x) && ((int)next_point->y == k + y)) {
                    return m;
                }
            }
        }
        next_point = next_point + 1;
    }
    return -1;
}
