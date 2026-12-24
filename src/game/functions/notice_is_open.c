/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00507c30.

extern int notice_window;

int notice_is_open()
{
    return notice_window != 0 ? 1 : 0;
}
