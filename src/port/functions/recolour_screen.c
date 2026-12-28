/* Replaces src/game/functions/recolour_screen.c.
 *
 * Changed: takes the marks of the paint layer off the screen it recolours.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../../platform/paint.h"

extern unsigned short follow_colour;
extern unsigned int framebuffer;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void recolour_screen(unsigned int name, int redraw)
{
    unsigned char *pixel;
    unsigned char this_table[256];
    int this_counter;
    int this_dead_pointer;

    this_dead_pointer = (int)this_table;
    pixel = (unsigned char *)framebuffer;
    load_file(name, this_table, 0x100);
    for (this_counter = 0; this_counter < 0x47b80; this_counter = this_counter + 1) {
        follow_colour = (unsigned short)*pixel;
        follow_colour = (unsigned short)this_table[(short)follow_colour];
        *pixel = (unsigned char)follow_colour;
        pixel = pixel + 1;
    }
    paint_clear((unsigned char *)framebuffer, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
    if (redraw != 0) {
        show_area(0, 0, 0x280, 0x1cc);
    }
}