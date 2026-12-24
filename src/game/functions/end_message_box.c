/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f8950.

int push_window();
int lower_message_box_count();

void end_message_box()
{
    lower_message_box_count();
    push_window(0);
}
