/* Replaces src/game/functions/draw_centred_text.c.
 *
 * Changed: the original returns nothing, yet callers use the result of its last call, which was still in the
 * register eax. This returns it.
 */
int draw_text(unsigned char *text, int x, int y, int font);
int text_width(int text, unsigned int font);

int draw_centred_text(unsigned int text_2, int x, unsigned int y, unsigned int font)
{
    int the_width;
    unsigned int the_text;

    the_text = text_2;
    the_width = 0;
    the_width = text_width(text_2, font);
    x = x - (the_width >> 1);
    return draw_text(text_2, x, y, font);
}
