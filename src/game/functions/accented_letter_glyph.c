/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00410bb0.

int accented_letter_glyph(unsigned char letter)
{
    int the_result;

    the_result = 9;
    switch (letter) {
    case 0xc6:
        return 0x2a;
    case 0xc4:
        return 0x28;
    case 0xc5:
        return 0x29;
    case 0xfc:
        return 0x40;
    case 0xfb:
        return 0x3f;
    case 0xf9:
        return 0x3d;
    case 0xfa:
        return 0x3e;
    case 0xc9:
        return 0x2d;
    case 0xd6:
        return 0x3a;
    case 0xdc:
        return 0x40;
    case 0xd1:
        return 0x35;
    case 0xa5:
        return 0x41;
    case 0xc7:
        return 0x2b;
    case 0xa3:
        return 0x35;
    case 0x9e:
        return 0x42;
    case 0xe6:
        return 0x2a;
    case 0xe9:
        return 0x2d;
    case 0xea:
        return 0x2e;
    case 0xeb:
        return 0x2f;
    case 0xe8:
        return 0x2c;
    case 0xf4:
        return 0x38;
    case 0xf6:
        return 0x3a;
    case 0xf2:
        return 0x36;
    case 0xf3:
        return 0x37;
    case 0xff:
        return 0x35;
    case 0xa2:
        return 0x35;
    case 0x9f:
        return 0x35;
    case 0xdf:
        return 0x43;
    case 0xe2:
        return 0x26;
    case 0xe4:
        return 0x28;
    case 0xe0:
        return 0x24;
    case 0xe5:
        return 0x29;
    case 0xe1:
        return 0x25;
    case 0xe7:
        return 0x2b;
    case 0xef:
        return 0x33;
    case 0x8c:
        return 0x32;
    case 0xec:
        return 0x30;
    case 0xed:
        return 0x31;
    }
    return the_result;
}
