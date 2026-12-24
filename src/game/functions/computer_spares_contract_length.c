/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f1f20.

int count_spares_teams(char);

int computer_spares_contract_length(char parts_supplier)
{
    int teams_supplied;

    teams_supplied = count_spares_teams(parts_supplier);
    if (teams_supplied >= 5) {
        return 0x10;
    } else {
        return (5 - teams_supplied) * 2 + 0x10;
    }
}
