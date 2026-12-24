/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00403630.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int mouse_x;
extern int mouse_y;

char mouse_is_inside(int left, int top, int right, int bottom)
{
    if (left > mouse_x) {
        return 0;
    }
    if (right < mouse_x) {
        return 0;
    }
    if (mouse_y < top) {
        return 0;
    }
    if (mouse_y > bottom) {
        return 0;
    }
    return 1;
}
