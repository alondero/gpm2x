/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b7e50.

extern unsigned char commentary_text;
extern unsigned char commentary_has_number;
int _itoa();
int strcat();
int strcpy();

void add_pos_sound(int number_2, char append)
{
    char the_number[12];
    char the_text[20];

    ++number_2;
    if (0x10 < number_2) {
        commentary_has_number = 1;
    }
    strcpy(the_text, "pos");
    _itoa(number_2, the_number, 10);
    strcat(the_text, the_number);
    strcat(the_text, ".wav!");
    if (append == 0) {
        strcpy(&commentary_text, the_text);
    }
    else {
        strcat(&commentary_text, the_text);
    }
}
