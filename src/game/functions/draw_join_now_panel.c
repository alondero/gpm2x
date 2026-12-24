/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00428990.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);

void draw_join_now_panel(void)
{
    int the_unread;
    int unread;

    unread = 0x84;
    the_unread = 0x128;
    text_colour = 0xb;
    draw_panel_text(load_text(0x267a), 0x14, 0x23, 0, 0xb);
}
