/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00475730.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned int graphics_buffer;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);

void load_research_pictures(void)
{
    control_pictures = page_button_pictures;
    load_file("general.edy", page_button_pictures, 0x9060);
    load_file("mecheads.edy", page_button_pictures + 0x9060, 0x3de0);
    load_file("des_ad.edy", page_button_pictures + 0xce40, 0x14a0);
    load_file("flasks.edy", graphics_buffer, 0xa00);
}
