/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00404890.

unsigned int menu_font_letter_width(unsigned char letter)
{
    unsigned int result;

    result = 0;
    switch(letter) {
    case 0x21:
    case 0x27:
    case 0x2e:
    case 0x3a:
    case 0x49:
    case 0x60:
    case 0x69:
    case 0x6c:
    case 0xb7:
        result = 3;
        break;
    case 0x28:
    case 0x29:
    case 0x2c:
    case 0x3b:
    case 0x6a:
    case 0xa1:
    case 0xa6:
    case 0xaa:
    case 0xb0:
    case 0xb9:
    case 0xba:
    case 0xcc:
    case 0xcd:
        result = 4;
        break;
    case 0x20:
    case 0x2d:
    case 0x31:
    case 0x3c:
    case 0x3e:
    case 0x5b:
    case 0x5d:
    case 0x66:
    case 0x72:
    case 0x74:
    case 0xad:
    case 0xb2:
    case 0xb3:
    case 0xb4:
    case 0xb8:
    case 0xce:
    case 0xcf:
    case 0xec:
    case 0xed:
    case 0xee:
    case 0xef:
    case 0xf7:
        result = 5;
        break;
    case 0x3d:
    case 0xa8:
    case 0xb6:
        result = 6;
        break;
    case 0x26:
    case 0x43:
    case 0x45:
    case 0x46:
    case 0x4c:
    case 0x53:
    case 0x76:
    case 0x79:
    case 0xab:
    case 0xb5:
    case 0xbb:
    case 0xc7:
    case 0xc8:
    case 0xc9:
    case 0xca:
    case 0xcb:
    case 0xde:
        result = 8;
        break;
    case 0x23:
    case 0x41:
    case 0x42:
    case 0x44:
    case 0x47:
    case 0x48:
    case 0x4b:
    case 0x4e:
    case 0x4f:
    case 0x50:
    case 0x51:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x78:
    case 0xa4:
    case 0xa5:
    case 0xaf:
    case 0xc0:
    case 0xc1:
    case 0xc2:
    case 0xc3:
    case 0xc4:
    case 0xc5:
    case 0xd1:
    case 0xd2:
    case 0xd3:
    case 0xd4:
    case 0xd5:
    case 0xd6:
    case 0xd8:
    case 0xd9:
    case 0xda:
    case 0xdb:
    case 0xdc:
    case 0xfd:
    case 0xff:
        result = 9;
        break;
    case 0x52:
    case 0x58:
    case 0x5a:
    case 0xd0:
        result = 0xa;
        break;
    case 0x4d:
    case 0x59:
    case 0x6d:
    case 0x77:
    case 0xa9:
    case 0xae:
    case 0xdd:
    case 0xe6:
        result = 0xb;
        break;
    case 0x25:
    case 0xbc:
    case 0xbd:
    case 0xbe:
        result = 0xc;
        break;
    case 0xc6:
        result = 0xd;
        break;
    case 0x57:
        result = 0xf;
        break;
    default:
        result = 7;
        break;
    }
    return result;
}
