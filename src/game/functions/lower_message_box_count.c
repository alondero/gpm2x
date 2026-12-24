/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f8970.

extern unsigned char window_stack_depth;

void lower_message_box_count(void)
{
    if (window_stack_depth != 0) {
        --window_stack_depth;
    }
}
