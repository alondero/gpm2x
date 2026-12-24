/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d0090.

extern short player_team;
int chassis_cost(int team, int seat);

int chassis_extra_cost(unsigned int team, int chassis_count)
{
    int seat;
    int result;

    result = 0;
    for (seat = 0; seat < chassis_count; seat++) {
        result = result + (chassis_cost((int)player_team, seat) - chassis_cost((int)player_team, 10));
    }
    return result;
}
