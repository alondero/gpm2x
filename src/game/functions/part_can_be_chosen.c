/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046e8c0.

unsigned int part_can_be_changed(unsigned int team, unsigned int seat, int component);
unsigned int component_has_choice(int component);

unsigned int part_can_be_chosen(unsigned int team, unsigned int seat, int component)
{
    if (component_has_choice(component) == 0) {
        return 0;
    }
    if (component == 0xf) {
        return part_can_be_changed(team, seat, component);
    }
    return 1;
}
