/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005389e0.

int poll_link_messages();

void __stdcall link_poll_loop(int a)
{
    while (1) {
        poll_link_messages();
    }
}
