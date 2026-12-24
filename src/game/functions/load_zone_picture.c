/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047a1a0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern int sponsor_zone_width[];
extern int sponsor_zone_height[];
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int strcpy();

void load_zone_picture(int position, unsigned int block, unsigned int buffer)
{
    char name [60];

    switch(position) {
    case 0:
        strcpy(name, "spons\\visor.edy");
        break;
    case 1:
        strcpy(name, "spons\\chin1.edy");
        break;
    case 2:
        strcpy(name, "spons\\topcrsh.edy");
        break;
    case 3:
        strcpy(name, "spons\\rearwing.edy");
        break;
    case 4:
        strcpy(name, "spons\\car_top1.edy");
        break;
    case 5:
        strcpy(name, "spons\\sidecar.edy");
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xb:
    case 0xc:
        strcpy(name, "spons\\legs_gen.edy");
        break;
    case 0xd:
    case 0x11:
        strcpy(name, "spons\\tleftarm.edy");
        break;
    case 0xe:
        strcpy(name, "spons\\bleftarm.edy");
        break;
    case 0xf:
    case 0x10:
        strcpy(name, "spons\\shldr.edy");
        break;
        strcpy(name, "spons\\shlderrt.edy");
        break;
    case 0x12:
        strcpy(name, "spons\\brghtarm.edy");
        break;
        strcpy(name, "spons\\trghtarm.edy");
        break;
    case 0x13:
        strcpy(name, "spons\\sidecrsh.edy");
        break;
    case 0x14:
    case 0x15:
        strcpy(name, "spons\\fwings.edy");
        break;
        strcpy(name, "spons\\rghtwing.edy");
        break;
    default:
        strcpy(name, "spons\\general.edy");
        break;
    }
    load_file_block(name, buffer,
        sponsor_zone_height[position] * sponsor_zone_width[position] &
        0xffff, block);
}
