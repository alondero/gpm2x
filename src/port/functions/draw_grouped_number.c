/* Replaces src/game/functions/draw_grouped_number.c.
 *
 * Changed: the original returns nothing, yet callers use the result of its last call, which was still in the
 * register eax. This returns it.
 */
extern char grouped_text[];
int draw_text();
int _ltoa();

int draw_grouped_number(int number, int x, int y, int font)
{
    char commas;
    char *the_grouped_text;
    int i;

    _ltoa(number, grouped_text, 0xa);
    the_grouped_text = grouped_text;
    for (i = 0; i < 0x11; i++) {
        if (*the_grouped_text == 0) {
            break;
        }
        the_grouped_text++;
    }
    commas = (char)((i - 1) / 3);
    if (commas > 0) {
        grouped_text[i + commas] = 0;
        while (commas > 0) {
            i--;
            grouped_text[i + commas] = grouped_text[i];
            i--;
            grouped_text[i + commas] = grouped_text[i];
            i--;
            grouped_text[i + commas] = grouped_text[i];
            commas--;
            grouped_text[i + commas] = 0x2c;
        }
    }
    return draw_text(grouped_text, x, y, font);
}
