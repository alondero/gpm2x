/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004129e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef struct { unsigned int values[4]; } rectangle_004129e0;
extern rectangle_004129e0 picture_area;
unsigned int load_page_picture(LPCSTR name, int x, int y, int width, int height, unsigned int flags);

void load_page_picture_area(unsigned int name, unsigned int *area, unsigned int flags)
{
    picture_area = *(rectangle_004129e0 *)area;
    load_page_picture(name, 0, 0, 0x280, 0x1cc, flags | 0x200);
    return;
}
