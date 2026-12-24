/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00511c50.

extern unsigned char driver_message_first[];
extern short focus_car;
extern char driver_message_shown[];
extern unsigned char driver_messages[];
extern unsigned char driver_message_next[];
extern short race_message_shown;
void show_race_message();

void show_newer_message(void)
{
    int *shown;
    int end;
    int oldest;

    oldest = driver_message_first[focus_car];
    end = driver_message_next[focus_car];
    shown = (int *)&driver_message_shown[focus_car];
    if (race_message_shown > 0) {
        race_message_shown--;
        show_race_message(0, race_message_shown);
    }
    if (oldest == end) {
        return;
    }
    if (*shown + 1 == end || (*shown == 9 && end == 0)) {
        return;
    }
    (*shown)++;
    if (*shown == 10) {
        *shown = 0;
    }
    show_race_message(1, driver_messages[*shown + focus_car * 10] + 1000);
}
