/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00531b40.

int send_race_text();

void send_plain_race_text(int target, int handle, int first, int second, int flags)
{
    send_race_text(0, target, handle, first, second, flags);
}
