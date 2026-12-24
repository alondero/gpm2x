/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
extern unsigned char unread_driver_flags_4[];
extern unsigned char driver_message_shown[];
extern unsigned char unread_driver_flags_1[];
extern unsigned char driver_message_first[];
extern unsigned char unread_driver_flags_2[];
extern unsigned char driver_message_next[];
extern unsigned char race_message_texts[][151];
extern short race_message_shown;

void clear_driver_messages()
{
    int i;
    int j;

    for (i = 0; i < 39; i++) {
        unread_driver_flags_4[i] = 0;
        driver_message_shown[i] = 0;
        unread_driver_flags_1[i] = 0;
        driver_message_first[i] = 0;
        unread_driver_flags_2[i] = 0;
        driver_message_next[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 151; j++) {
            race_message_texts[i][j] = 0;
        }
    }
    race_message_shown = 9;
}
