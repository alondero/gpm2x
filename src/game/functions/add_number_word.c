/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b7ef0.

extern unsigned char commentary_text;
int strcat();
int strcpy();

void add_number_word(unsigned int number, char join)
{
    char text [20];

    strcpy(text, "c");
    switch(number) {
    case 0:
        strcat(text, "0");
        break;
    case 1:
        strcat(text, "1");
        break;
    case 2:
        strcat(text, "2");
        break;
    case 3:
        strcat(text, "3");
        break;
    case 4:
        strcat(text, "4");
        break;
    case 5:
        strcat(text, "5");
        break;
    case 6:
        strcat(text, "6");
        break;
    case 7:
        strcat(text, "7");
        break;
    case 8:
        strcat(text, "8");
        break;
    case 9:
        strcat(text, "9");
        break;
    case 10:
        strcat(text, "10");
        break;
    case 0xb:
        strcat(text, "11");
        break;
    case 0xc:
        strcat(text, "12");
        break;
    case 0xd:
        strcat(text, "13");
        break;
    case 0xe:
        strcat(text, "14");
        break;
    case 0x14:
        strcat(text, "20");
        break;
    default:
        strcat(text, "ceuro");
        break;
    }
    strcat(text, ".wav!");
    if (join == 0) {
        strcpy(&commentary_text, text);
    }
    else {
        strcat(&commentary_text, text);
    }
}
