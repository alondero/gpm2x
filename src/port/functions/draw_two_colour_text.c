/* Replaces src/game/functions/draw_two_colour_text.c.
 *
 * Changed: the original returns nothing, yet callers use the result of its last call, which was still in the
 * register eax. This returns it.
 */
extern char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);

int draw_two_colour_text(int text, unsigned int text_2, unsigned char colour, unsigned char colour_2, unsigned int x, unsigned int y, unsigned int font)
{
    text_colour = colour;
    x = draw_text(text, x, y, font) + 3;
    text_colour = colour_2;
    return draw_text(text_2, x, y, font);
}
