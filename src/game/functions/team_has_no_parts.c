/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00464e40.

unsigned int car_has_no_parts(int team, int seat);

unsigned int team_has_no_parts(unsigned int team)
{
    if ((car_has_no_parts(team, 0)) && (car_has_no_parts(team, 1)) && (car_has_no_parts(team, 2))) {
        return 1;
    }
    else {
        return 0;
    }
}
