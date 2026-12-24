/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00430b50.

int name_chassis(int team, int seat);

void name_every_chassis(void)
{
    int j;
    int i;

    for (i = 0; i < 0xd; i = i + 1) {
        for (j = 0; j < 3; j = j + 1) {
            name_chassis(i, j);
        }
    }
}
