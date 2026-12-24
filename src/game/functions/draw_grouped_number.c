/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00403830.

extern char grouped_text[];
int draw_text();
int _ltoa();

void draw_grouped_number(int number, int x, int y, int font)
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
    draw_text(grouped_text, x, y, font);
    return;
}
