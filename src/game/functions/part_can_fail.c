/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005115b0.

int part_can_be_changed();

int part_can_fail(int team, int seat, int component)
{
    if (component == 9 || component == 8 || component == 0xa || component == 0x10) {
        return 0;
    } else {
        return part_can_be_changed(team, seat, component);
    }
}
