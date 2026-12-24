/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00464cd0.

#include "team.h"

extern unsigned int page_draw;
int draw_driver_aids_page(void);
unsigned char * newest_part(int team, int component);

int part_worth_swapping(int team, int other_team, int component_to_skip)
{
    int component;
    int this_biggest_lead;
    int result;
    int theirs;
    int our_part;

    component = 0;
    this_biggest_lead = 0;
    result = -1;
    if (page_draw == (void *)draw_driver_aids_page) {
        for (component = 0x13; component < 0x1c; component = component + 1) {
            theirs = (int)teams[other_team].line_progress[component];
            our_part = (int)teams[team].line_progress[component];
            if (((our_part <= theirs) && (this_biggest_lead < theirs - our_part)) && (component != component_to_skip)) {
                this_biggest_lead = theirs - our_part;
                result = component;
            }
        }
    }
    else {
        for (; component < 0x13; component = component + 1) {
            theirs = newest_part(other_team, component);
            our_part = newest_part(team, component);
            if (((((our_part <= theirs) && (this_biggest_lead < theirs - our_part)) && (component != 8)) &&
                ((component != 9 && (component != 10)))) && (component != component_to_skip)) {
                this_biggest_lead = theirs - our_part;
                result = component;
            }
        }
    }
    return result;
}
