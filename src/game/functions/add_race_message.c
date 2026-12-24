/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00512f50.

extern char race_message_texts[];
extern short race_message_shown;
int strcpy();
void show_race_message();

void add_race_message(char *text)
{
    int i;

    for (i = 0; i < 9; i++) {
        strcpy(&race_message_texts[i * 151], &race_message_texts[(i + 1) * 151]);
    }
    strcpy(race_message_texts + 0x54f, text);
    race_message_shown = 9;
    show_race_message(0, race_message_shown);
}
