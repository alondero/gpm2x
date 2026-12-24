/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004036a0.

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

char mouse_is_in_tile(int x, int y)
{
    if (x > mouse_x) {
        return 0;
    }
    if (x + 0x20 < mouse_x) {
        return 0;
    }
    if (mouse_y < y) {
        return 0;
    }
    if (y + 0x20 < mouse_y) {
        return 0;
    }
    return 1;
}
