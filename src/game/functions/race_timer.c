/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0048b2a0.

#include "network_state.h"

extern char has_baton;
extern unsigned int ticks_without_baton;
extern unsigned char baton_idle_steps;
extern unsigned int allocated_cars;
extern unsigned char race_timer_is_running;
extern unsigned char window_stack_depth;
int race_step(void);
int write_link_packet(unsigned char kind, int size);

void race_timer(void)
{
    unsigned char unread;

    unread = window_stack_depth;
    if (race_timer_is_running != 0) {
    }
    else {
        if ((network.mode == 99) || (network.mode == 1)) {
            baton_idle_steps++;
            if ((7 < baton_idle_steps) && (has_baton != 0)) {
                baton_idle_steps = 0;
                ticks_without_baton = 0;
                write_link_packet(1, 0);
            }
        }
        race_timer_is_running = 1;
        if (allocated_cars != 0) {
            race_step();
        }
        race_timer_is_running = 0;
    }
}
