/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00518e90.

#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern int app_instance;
extern int small_pictures;
void draw_page_background();
void draw_text();
void draw_picture();
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void draw_test_programme_page(void)
{
    int x_2;
    int e;

    e = 0;
    x_2 = 0x32;
    draw_page_background(0x31);
    text_colour = 0xdc;
    draw_text(load_text(0x1d92), x_2, 0x5a, 0);
    text_colour = 0xb;
    draw_text(load_text(0x2321), x_2, 0x41, 0);
    text_colour = 0xb;
    for (; e < 6; e++) {
        draw_picture(0, 0xc8, e * 25 + 0x96, 0x14, 0x14, (int)&small_pictures);
        draw_text(load_text(e + 0x1d93), x_2, e * 25 + 0x96, 0);
    }
}
