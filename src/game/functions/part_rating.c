/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045b510.

#include "team.h"

extern unsigned char part_count[];
unsigned char * newest_part(int team, int component);

int part_rating(int team, int component, int other_part)
{
    int the_result;
    int this_part;
    int part;

    the_result = 0;
    this_part = (unsigned int)teams[team].part_owned[component][other_part];
    if ((unsigned int)(unsigned char)part_count[component] - 1 == this_part) {
        part = newest_part(team, component);
        if ((unsigned int)(unsigned char)part_count[component] - 1 == part) {
            ++part;
        }
        the_result = (part * 100) / (int)(unsigned int)(unsigned char)part_count[component];
        the_result = the_result + 5;
    }
    else {
        if (other_part != 0) {
            the_result = ((other_part + 1) * 100) /
                (int)(unsigned int)(unsigned char)part_count[component];
        }
        else {
            if (other_part == 0) {
                the_result = 1;
            }
        }
    }
    if (100 < the_result) {
        the_result = 100;
    }
    return the_result;
}
