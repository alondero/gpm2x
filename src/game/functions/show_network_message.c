/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00531b00.

int show_message_over_race();
int send_plain_race_text();

void show_network_message(int handle, int text, int title, int flags)
{
    send_plain_race_text(0xfe, handle, text, title, flags);
    show_message_over_race(handle, text, title, flags);
}
