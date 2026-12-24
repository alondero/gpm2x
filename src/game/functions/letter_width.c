/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00403d60.

int big_font_letter_width(char);
int label_letter_width(char);
int title_font_letter_width(char);
int menu_font_letter_width(char);
int panel_font_letter_width(char);

int letter_width(char letter, int font)
{
    int width;

    width = 0;
    switch (font) {
    case 7:
        width += menu_font_letter_width(letter);
        break;
    case 4:
        width++;
    case 2:
    case 5:
    case 6:
        width += title_font_letter_width(letter);
        break;
    case 9:
    case 10:
        width += big_font_letter_width(letter);
        break;
    case 8:
        width += panel_font_letter_width(letter);
        break;
    case 3:
    default:
        width += label_letter_width(letter);
        break;
    }
    return width;
}
