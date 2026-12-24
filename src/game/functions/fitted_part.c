/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00456dc0.

#include "chassis.h"

int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode)
{
    unsigned char *the_part;

    switch(component) {
    case 0:
        the_part = chassis[team][seat].part;
        break;
    case 1:
        the_part = &chassis[team][seat].part[1];
        break;
    case 2:
        the_part = &chassis[team][seat].part[2];
        break;
    case 3:
        the_part = &chassis[team][seat].part[3];
        break;
    case 4:
        the_part = &chassis[team][seat].part[4];
        break;
    case 5:
        the_part = &chassis[team][seat].part[5];
        break;
    case 6:
        the_part = &chassis[team][seat].part[6];
        break;
    case 8:
        the_part = &chassis[team][seat].part[7];
        break;
    case 7:
        the_part = &chassis[team][seat].part[8];
        break;
    case 9:
        the_part = &chassis[team][seat].part[9];
        break;
    case 10:
        the_part = &chassis[team][seat].part[10];
        break;
    case 0xb:
        the_part = &chassis[team][seat].part[11];
        break;
    case 0xc:
        the_part = &chassis[team][seat].part[12];
        break;
    case 0xd:
        the_part = &chassis[team][seat].part[13];
        break;
    case 0xe:
        the_part = &chassis[team][seat].part[14];
        break;
    case 0xf:
        the_part = &chassis[team][seat].part[15];
        break;
    case 0x10:
        the_part = &chassis[team][seat].part[16];
        break;
    case 0x11:
        the_part = &chassis[team][seat].part[17];
        break;
    case 0x12:
        the_part = &chassis[team][seat].part[18];
        break;
    }
    if (mode == 1) {
        *the_part = part;
    }
    return *the_part;
}
