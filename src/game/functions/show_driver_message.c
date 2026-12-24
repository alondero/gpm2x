/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005130a0.

extern unsigned char driver_message_first[];
extern short focus_car;
extern unsigned char driver_message_shown[];
extern unsigned char driver_messages[];
extern unsigned char driver_message_next[];
void show_race_message();

void show_driver_message()
{
    if (driver_message_first[0 + focus_car] == driver_message_next[focus_car]) {
    } else {
        show_race_message(1, driver_messages[driver_message_shown[focus_car] + focus_car * 10] + 0x3e8);
    }
}
