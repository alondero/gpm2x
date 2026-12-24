/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407d40.

int letter_width(unsigned char letter, int font);

int text_width(char *text, unsigned int font)
{
    int index_3;
    char letter;
    int acc_2;

    acc_2 = 0;
    index_3 = 0;
    while ((letter = text[index_3++]) != 0) {
        acc_2 += letter_width(letter, font);
    }
    return acc_2;
}
