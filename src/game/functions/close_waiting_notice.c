/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00509f70.

extern int waiting_notice;
void close_notice();
void set_cursor();

void close_waiting_notice()
{
    if (waiting_notice != 0) {
        close_notice();
    }
    set_cursor(0x7f00);
}
