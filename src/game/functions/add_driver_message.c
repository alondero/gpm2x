/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00511b00.

extern unsigned char driver_message_first[];
extern unsigned char driver_message_shown[];
extern unsigned char driver_messages[];
extern short focus_car;
extern unsigned char driver_message_next[];
extern unsigned char last_driver_message[];
void show_race_message();

void add_driver_message(int message)
{
    int unread;

    unread = 0;
    if (last_driver_message[focus_car] != message || message == 7 || message == 8) {
        show_race_message(1, message + 0x3e8);
        driver_messages[focus_car * 10 + driver_message_next[focus_car]] = message;
        last_driver_message[focus_car] = message;
        driver_message_shown[focus_car] = driver_message_next[focus_car];
        driver_message_next[focus_car]++;
        if (driver_message_next[focus_car] == 10) {
            driver_message_next[focus_car] = 0;
        }
        if (driver_message_first[0 + focus_car] == driver_message_next[focus_car]) {
            driver_message_first[focus_car]++;
            if (driver_message_first[focus_car] == 10) {
                driver_message_first[focus_car] = 0;
            }
        }
    }
}
