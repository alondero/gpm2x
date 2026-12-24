/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040bd00.

extern int pressed_key;
int FUN_00409c40();

void ignore_key()
{
    FUN_00409c40(pressed_key);
    pressed_key = 0;
}
