/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00511d40.

extern unsigned char driver_message_first[];
extern short focus_car;
extern char driver_message_shown[];
extern unsigned char driver_messages[];
extern unsigned char driver_message_next[];
extern short race_message_shown;
void show_race_message();

void show_older_message(void)
{
    int before;
    int *message_shown;
    int first;
    int end;

    first = driver_message_first[focus_car];
    end = driver_message_next[focus_car];
    message_shown = (int *)&driver_message_shown[focus_car];
    if (race_message_shown < 9) {
        race_message_shown++;
        show_race_message(0, race_message_shown);
    }
    if (first == end) {
        return;
    }
    if (*message_shown == first) {
        return;
    }
    before = *message_shown;
    (*message_shown)--;
    if (before == 0) {
        *message_shown = 9;
    }
    show_race_message(1, driver_messages[*message_shown + focus_car * 10] + 1000);
}
