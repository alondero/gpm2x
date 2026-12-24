/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d1cb0.

extern signed char weather_now;

int ideal_suspension(int first, int second, int mode)
{
    int value;

    value = first & 7;
    if (mode == 2 || mode == 0)
    {
        if (second > 2 && value < 4)
        {
            ++value;
        }
    }
    if (mode == 3 || mode == 1)
    {
        if (value != 0)
        {
            --value;
        }
        if (second > 2 && value < 4 && first < 4)
        {
            ++value;
        }
    }
    if (weather_now >= 2)
    {
        if (value > 0)
        {
            --value;
        }
    }
    return value;
}
