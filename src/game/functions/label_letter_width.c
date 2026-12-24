/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00404210.

unsigned int label_letter_width(unsigned char letter)
{
    unsigned int width;

    width = 0;
    switch(letter) {
    case 0x80:
    case 0x82:
        width = 0xf;
        break;
    case 0x81:
    case 0x83:
        width = 8;
        break;
    case 0x21:
    case 0x27:
    case 0x2e:
    case 0x3a:
    case 0x49:
    case 0x60:
    case 0x69:
    case 0x6c:
    case 0xa1:
    case 0xa6:
        width = 3;
        break;
    case 0x28:
    case 0x29:
    case 0x2c:
    case 0x3b:
    case 0x6a:
    case 0xb4:
    case 0xb7:
    case 0xb9:
        width = 4;
        break;
    case 0x20:
    case 0x31:
    case 0x3c:
    case 0x3e:
    case 0x5b:
    case 0x5d:
    case 0x66:
    case 0x72:
    case 0x74:
    case 0xa8:
    case 0xaa:
    case 0xad:
    case 0xb0:
    case 0xb1:
    case 0xb2:
    case 0xb3:
    case 0xb6:
    case 0xb8:
    case 0xba:
    case 0xcc:
    case 0xcd:
    case 0xec:
    case 0xed:
    case 0xee:
    case 0xef:
        width = 5;
        break;
    case 0x2d:
    case 0x6b:
    case 0xa7:
    case 0xac:
    case 0xce:
    case 0xcf:
    case 0xdf:
        width = 6;
        break;
    case 0x26:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x48:
    case 0x4b:
    case 0x4e:
    case 0x52:
    case 0x53:
    case 0x55:
    case 0x58:
    case 0x59:
    case 0x5a:
    case 0xab:
    case 0xaf:
    case 0xbb:
    case 0xc7:
    case 0xd1:
        width = 8;
        break;
    case 0x23:
    case 0x41:
    case 0x47:
    case 0x4d:
    case 0x4f:
    case 0x51:
    case 0x56:
    case 0x6d:
    case 0xa2:
    case 0xa4:
    case 0xd8:
    case 0xd9:
    case 0xda:
    case 0xdb:
    case 0xdc:
    case 0xdd:
        width = 9;
        break;
    case 0xa5:
    case 0xc4:
    case 0xd0:
    case 0xd2:
    case 0xd3:
    case 0xd4:
    case 0xd5:
    case 0xd6:
        width = 0xa;
        break;
    case 0x77:
    case 0xae:
    case 0xbc:
    case 0xbd:
    case 0xbe:
    case 0xc0:
    case 0xc1:
    case 0xc2:
    case 0xc3:
    case 0xc5:
    case 0xc6:
    case 0xf7:
        width = 0xb;
        break;
    case 0x25:
    case 0xa9:
    case 0xe6:
        width = 0xc;
        break;
    case 0x57:
        width = 0xd;
        break;
    default:
        width = 7;
        break;
    }
    return width - 1;
}
