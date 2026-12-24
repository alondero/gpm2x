/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045b630.

#include "chassis.h"

extern unsigned char * gear_box_names[];
extern unsigned char * side_pod_names[];
extern unsigned char * skirt_names[];
extern unsigned char * vane_names[];
extern unsigned char * cooling_system_names[];
extern unsigned char * nose_cone_names[];
extern unsigned char * electrical_system_names[];
extern unsigned char * brake_names[];
extern unsigned char * suspension_names[];
extern unsigned char * transmission_names[];
extern unsigned char * steering_names[];
extern unsigned char * engine_management_names[];
extern unsigned char * front_wing_names[];
extern unsigned char * rear_wing_names[];
extern unsigned char * air_box_names[];
extern unsigned char * fuel_tank_names[];
extern unsigned char * stepped_bottom_names[];

unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part)
{
    unsigned char *result;

    switch(component) {
    case 0:
        result = electrical_system_names[name_number];
        *part = (unsigned int)chassis[team][seat].part[0];
        break;
    case 1:
        result = cooling_system_names[name_number];
        *part = (unsigned int)chassis[team][seat].part[1];
        break;
    case 2:
        result = gear_box_names[name_number];
        *part = (unsigned int)chassis[team][seat].part[2];
        break;
    case 3:
        result = suspension_names[name_number];
        *part = (unsigned int)chassis[team][seat].part[3];
        break;
    case 4:
        result = brake_names[name_number];
        *part = (unsigned int)chassis[team][seat].part[4];
        break;
    case 5:
        result = transmission_names[name_number];
        *part = (unsigned int)chassis[team][seat].part[5];
        break;
    case 6:
        result = engine_management_names[name_number];
        *part = (unsigned int)chassis[team][seat].part[6];
        break;
    case 8:
        result = engine_management_names[0];
        *part = (unsigned int)chassis[team][seat].part[7];
        break;
    case 7:
        result = steering_names[name_number];
        *part = (unsigned int)chassis[team][seat].part[8];
        break;
    case 9:
        result = engine_management_names[0];
        *part = (unsigned int)chassis[team][seat].part[9];
        break;
    case 10:
        result = fuel_tank_names[name_number];
        *part = (unsigned int)chassis[team][seat].part[10];
        break;
    case 0xb:
        *part = (unsigned int)chassis[team][seat].part[11];
        result = side_pod_names[name_number];
        break;
    case 0xc:
        *part = (unsigned int)chassis[team][seat].part[12];
        result = air_box_names[name_number];
        break;
    case 0xd:
        *part = (unsigned int)chassis[team][seat].part[13];
        result = front_wing_names[name_number];
        break;
    case 0xe:
        *part = (unsigned int)chassis[team][seat].part[14];
        result = rear_wing_names[name_number];
        break;
    case 0xf:
        *part = (unsigned int)chassis[team][seat].part[15];
        result = stepped_bottom_names[name_number];
        break;
    case 0x10:
        *part = (unsigned int)chassis[team][seat].part[16];
        result = skirt_names[name_number];
        break;
    case 0x11:
        *part = (unsigned int)chassis[team][seat].part[17];
        result = vane_names[name_number];
        break;
    case 0x12:
        *part = (unsigned int)chassis[team][seat].part[18];
        result = nose_cone_names[name_number];
        break;
    }
    return result;
}
