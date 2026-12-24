/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040d8d0.

extern int toupper();

int big_letter_width(char letter, char font)
{
    int the_result;

    if (font == 4) {
        switch (toupper(letter)) {
        case 0x32:
        case 0x43:
        case 0x47:
        case 0x48:
        case 0x4b:
        case 0x53:
        case 0x55:
        case 0x58:
        case 0x91:
        case 0x99:
            the_result = 0x10;
            break;
        case 0x42:
        case 0x44:
        case 0x4a:
        case 0x52:
        case 0x8e:
        case 0x8f:
        case 0xa5:
            the_result = 0xf;
            break;
        case 0x45:
        case 0x50:
            the_result = 0xe;
            break;
        case 0x46:
        case 0x4c:
        case 0x80:
        case 0x9a:
            the_result = 0xd;
            break;
        case 0x31:
        case 0x90:
        case 0xe1:
            the_result = 0xc;
            break;
        case 0x27:
        case 0x49:
            the_result = 5;
            break;
        case 0x20:
            the_result = 8;
            break;
        default:
            the_result = 0x11;
            break;
        }
    }
    return the_result;
}
