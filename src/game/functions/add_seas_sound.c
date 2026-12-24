/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b77b0.

extern unsigned char commentary_text;
int _itoa();
int strcat();
int strcpy();

void add_seas_sound(int number_2, char append, char variant)
{
    char the_number[12];
    char the_text[20];

    strcpy(the_text, "seas");
    _itoa(number_2, the_number, 10);
    strcat(the_text, the_number);
    switch ((int)variant) {
    case 1:
        strcat(the_text, "a");
        break;
    case 2:
        strcat(the_text, "b");
        break;
    default:
        break;
    }
    strcat(the_text, ".wav!");
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
