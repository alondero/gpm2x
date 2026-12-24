/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00481790.

#include "car.h"

extern unsigned char pit_queue;
int pit_queue_length(void);
int remove_from_pit_queue(int place);
int show_pit_stops(int team, unsigned int seat, unsigned int param_3);
int enter_race(void);

void show_next_pit_stop(void)
{
    if (pit_queue_length() != 0) {
        show_pit_stops((int)cars[(unsigned int)pit_queue].team,
            cars[(unsigned int)pit_queue].seat, 1);
        remove_from_pit_queue(0);
    }
    else {
        enter_race();
    }
}
