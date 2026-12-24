/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049d8e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char session_type;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);

void draw_times_heading(void)
{

    text_colour = 10;
    draw_text(load_text(0x12c2), 0x1c, 0x22, 0);
    draw_text(load_text(0x1bfb), 0x2f, 0x22, 0);
    draw_text(load_text(0x115e), 0xa1, 0x22, 0);
    if (session_type == 5) {
        draw_text(load_text(0x1bfc), 0xd7, 0x22, 0);
    }
    else if (session_type == 2) {
        draw_text(load_text(0x3b3d), 0xd7, 0x22, 0);
    }
    else {
        draw_text(load_text(0x1bfd), 0xd7, 0x22, 0);
    }
    draw_text(load_text(0x922), 0x10f, 0x22, 0);
}
