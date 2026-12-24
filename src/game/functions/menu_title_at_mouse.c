/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00409c50.

char mouse_is_inside(unsigned int left, int top, unsigned int right, int bottom);

unsigned int menu_title_at_mouse(void)
{
    int result;

    if (mouse_is_inside(10, 0, 0x2f, 0x13) == 1) {
        result = 1;
    }
    else {
        if (mouse_is_inside(0x32, 0, 100, 0x13) == 1) {
            result = 2;
        }
        else {
            if (mouse_is_inside(0x73, 0, 0xbe, 0x13) == 1) {
                result = 3;
            }
            else {
                result = 0;
            }
        }
    }
    return result;
}
