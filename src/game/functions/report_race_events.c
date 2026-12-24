/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051e0a0.

#include "coverage.h"
#include "driver.h"

void send_mail();
void add_news();

void report_race_events(int mode)
{
    int the_driver;
    int i;
    int the_other_subject;
    int action_2;

    i = 0;
    the_driver = race_events[i].driver;
    the_other_subject = race_events[i].other_subject;
    action_2 = race_events[i].action;
    for (; i < 0x14; i++) {
        switch (race_events[i].kind) {
        case 1:
            if (mode == 1) {
                add_news(0x15, the_driver, the_other_subject);
                send_mail(drivers[the_driver].team, 0, 9, the_driver, the_other_subject, action_2, -1);
            }
            break;
        case 2:
            if (mode == 1) {
            }
            break;
        }
    }
}
