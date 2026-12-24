/* Replaces src/game/functions/draw_panel_text.c.
 *
 * Changed: the original returns nothing, yet callers use the result of its last call, which was still in the
 * register eax. This returns it.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int panel_y;
extern unsigned char text_colour;
extern unsigned int panel_x;
int draw_text(unsigned char *text, int x, int y, int font);

int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour)
{
    text_colour = colour;
    return draw_text(text, panel_x + x, panel_y + y, font);
}
