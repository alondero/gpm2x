/* Replaces src/game/functions/draw_money.c.
 *
 * Changed: the original returns nothing, yet callers use the result of its last call, which was still in the
 * register eax. This returns it.
 */
extern char currency_glyph;
int draw_text(unsigned char *text, int x, int y, int font);
int format_money(char currency, char *text, char *prefix, unsigned int amount);

int draw_money(int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font)
{
    unsigned char text [120];

    format_money(currency_glyph, text, prefix, amount);
    return draw_text(text, x, y, font);
}
