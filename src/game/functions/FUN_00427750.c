/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00427750.

int rand();

int FUN_00427750(int param_1)
{
    int roll;

    roll = -param_1;
    roll++;
    if (roll > 0x30) {
        roll = rand() * 48 / 0x7fff;
    }
    roll = roll + 0x30;
    return roll;
}
