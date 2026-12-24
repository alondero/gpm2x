/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d0030.

extern short player_team;
int chassis_cost(int team, int seat);

int chassis_order_cost(unsigned int team, int count)
{
    int i;
    unsigned int result;

    result = 0;
    for (i = 0; i < count; i = i + 1) {
        result = result + chassis_cost((int)player_team, 10);
    }
    return result;
}
