/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00457d80.

int tyre_pressure_step(int value)
{
    int result;

    if (value == -0x69 || value == -0x46)
    {
        result = -3;
    }
    else if (value >= 0x28 && value <= 0x82)
    {
        result = 0;
    }
    else if (value >= 0x82 && value <= 0xb4)
    {
        result = -1;
    }
    else if (value >= 0)
    {
        result = 1;
    }
    else if (value >= -0x46)
    {
        result = 2;
    }
    else
    {
        result = -2;
    }
    return result;
}
