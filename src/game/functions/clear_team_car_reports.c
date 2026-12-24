/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046eeb0.

void clear_car_report();

void clear_team_car_reports(int team)
{
    int i;

    for (i = 0; i < 3; i = i + 1) {
        clear_car_report(team, i);
    }
}
