/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050b630.

extern int graphics_buffer;
extern int draw_picture();
extern int upper_case();
extern int strcpy();

void draw_big_letters(int text, int x, int y)
{
    char the_text[40];
    char the_picture;
    int text_2;
    int spacing;

    strcpy((int)the_text, text);
    upper_case((int)the_text);
    text_2 = (int)the_text;
    while ((the_picture = *(char *)(text_2++)) != 0) {
        switch ((unsigned char)the_picture) {
        case 0x57:
            spacing = 0x14;
            break;
        case 0x4d:
        case 0x58:
            spacing = 0x13;
            break;
        case 0x59:
            spacing = 0x12;
            break;
        case 0x34:
        case 0x41:
            spacing = 0x11;
            break;
        case 0x4a:
        case 0x4b:
        case 0x4e:
            spacing = 0x10;
            break;
        case 0x52:
        case 0x56:
        case 0x5a:
            spacing = 0xf;
            break;
        case 0x4f:
        case 0x51:
        case 0x54:
            spacing = 0xe;
            break;
        case 0xf3:
            the_picture = 0x4f;
            spacing = 0xe;
            break;
        case 0x45:
        case 0xe9:
            the_picture = 0x45;
        case 0x46:
        case 0x4c:
            spacing = 0xb;
            break;
        case 0x31:
            spacing = 8;
            break;
        case 0x2d:
        case 0x49:
            spacing = 6;
            break;
        case -0x24:
            the_picture = 0x55;
            spacing = 0xd;
            break;
        case 0x20:
            spacing = 0xa;
            break;
        default:
            spacing = 0xd;
        }
        if (the_picture >= 0x41) {
            the_picture = the_picture - 0x41;
        }
        else {
            if (the_picture >= 0x30 && the_picture <= 0x39) {
                the_picture = the_picture - 0x16;
            }
            else {
                the_picture = 0x24;
            }
        }
        draw_picture(the_picture, x, y, 0x14, 0x10, graphics_buffer);
        x += spacing;
    }
}
