/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411bf0.

extern int toupper();

void upper_case(char *text)
{
    char the_letter;

    while ((the_letter = *text) != 0) {
        if ((unsigned char)the_letter > 0x7f) {
            switch (the_letter) {
            case -4:
                the_letter = 0xdc;
                break;
            case -0x17:
                the_letter = 0xc9;
                break;
            case -0x1c:
                the_letter = 0xc4;
                break;
            case -0xa:
                the_letter = 0xd6;
                break;
            }
            *text = the_letter;
            text++;
        }
        else {
            *text = toupper(the_letter);
            text++;
        }
    }
}
