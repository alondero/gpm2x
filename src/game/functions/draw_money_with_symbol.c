/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407610.

extern char text_colour;
extern short currency_choice;
int draw_grouped_number(long number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);

void draw_money_with_symbol(int number, unsigned int x, unsigned int y, unsigned int font)
{
    int old_colour;
    char text[2] = {0x24, 0};

    old_colour = text_colour;
    if (currency_choice == 1) {
        text[0] = 0x7b;
    }
    else if (currency_choice == 2) {
        text[0] = 0x7c;
    }
    x = draw_text(text, x, y, font) + 5;
    text_colour = old_colour;
    draw_grouped_number(number, x, y, font);
    return;
}
