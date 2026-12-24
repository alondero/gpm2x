/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00427d10.

int panel_letter_width(unsigned char letter)
{
    int the_result;

    the_result = 9;
    switch (letter) {
    case 0xc6:
        the_result = 0x10;
        break;
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x36:
    case 0x41:
    case 0x45:
    case 0x47:
    case 0x4e:
    case 0x4f:
    case 0x51:
    case 0x53:
    case 0x55:
    case 0x59:
    case 0x66:
    case 0x67:
    case 0x75:
    case 0xc4:
    case 0xc5:
    case 0xc9:
    case 0xd1:
    case 0xd6:
    case 0xdc:
    case 0xf9:
    case 0xfa:
    case 0xfb:
    case 0xfc:
        the_result = 0xa;
        break;
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x42:
    case 0x44:
    case 0x54:
    case 0x5a:
    case 0x76:
    case 0x77:
    case 0xa5:
        the_result = 0xb;
        break;
    case 0x43:
    case 0x46:
    case 0x4a:
    case 0x4d:
    case 0x56:
    case 0x57:
    case 0xc7:
        the_result = 0xc;
        break;
    case 0x48:
    case 0x52:
    case 0x58:
    case 0x9e:
    case 0xa3:
        the_result = 0xd;
        break;
    case 0x50:
    case 0x6d:
        the_result = 0xe;
        break;
    case 0x3f:
    case 0x49:
    case 0x4b:
    case 0x4c:
    case 0x65:
    case 0x68:
    case 0x6b:
    case 0x6e:
    case 0x71:
    case 0x72:
    case 0x78:
    case 0xe6:
    case 0xe8:
    case 0xe9:
    case 0xea:
    case 0xeb:
        the_result = 9;
        break;
    case 0x20:
    case 0x28:
    case 0x2f:
    case 0x64:
    case 0x6f:
    case 0x73:
    case 0x79:
    case 0x9f:
    case 0xa2:
    case 0xdf:
    case 0xf2:
    case 0xf3:
    case 0xf4:
    case 0xf6:
    case 0xff:
        the_result = 8;
        break;
    case 0x29:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x6a:
    case 0x70:
    case 0x7a:
    case 0xe0:
    case 0xe1:
    case 0xe2:
    case 0xe4:
    case 0xe5:
    case 0xe7:
        the_result = 7;
        break;
    case 0x74:
        the_result = 6;
        break;
    case 0x22:
    case 0x6c:
        the_result = 5;
        break;
    case 0x27:
    case 0x2e:
        the_result = 1;
        break;
    case 0x2c:
        the_result = 2;
        break;
    case 0x69:
    case 0x8c:
    case 0xec:
    case 0xed:
    case 0xee:
    case 0xef:
        the_result = 4;
        break;
    }
    return the_result;
}
