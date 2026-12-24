/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ce400.

extern unsigned char part_count[];

int component_has_choice(int component);
int part_name(int team, int seat, int component, int name_number, int *part);

int part_can_be_changed(int first, int second, int index)
{
    int part;

    if (!component_has_choice(index))
    {
        return 0;
    }
    else if (index == 0x11)
    {
        part_name(first, second, index, 0, &part);
        if (part == 0)
        {
            return 0;
        }
    }
    else if (index == 0xf)
    {
        part_name(first, second, index, 0, &part);
        if ((int)part_count[index] - 1 == part)
        {
            return 0;
        }
    }
    return 1;
}
