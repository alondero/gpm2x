/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040bc70.

extern unsigned char secret_letters_typed;
extern int pressed_key;
struct block_10 { char bytes[10]; };
extern int ignore_key();
extern int show_cheat_panel();
extern int tolower();

void main_page_key(void)
{
    char secret_word[12];

    *(struct block_10 *)secret_word = *(struct block_10 *)"iamacheat";
    if (*(char *)(secret_word + secret_letters_typed) == tolower(pressed_key)) {
        secret_letters_typed++;
        if (*(char *)(secret_word + secret_letters_typed) == 0) {
            secret_letters_typed = 0;
            show_cheat_panel();
        }
    }
    else {
        secret_letters_typed = 0;
    }
    ignore_key();
}
