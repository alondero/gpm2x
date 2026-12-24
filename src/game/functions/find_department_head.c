/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004415c0.

int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);

void find_department_head(unsigned int kind, unsigned int team)
{
    switch(kind) {
    case 4:
        find_designer(team);
        break;
    case 5:
        find_engineer(team);
        break;
    case 6:
        find_mechanic(team);
        break;
    case 7:
        find_commercial_manager(team);
        break;
    }
}
