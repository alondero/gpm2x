/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00457e40.

unsigned int tyre_pressure_string(int pressure)
{
    unsigned int result;

    if (pressure == -3) {
        result = 0x26ae;
    }
    else if (pressure == 0) {
        result = 0x26ad;
    }
    else if (pressure == -1) {
        result = 0x26af;
    }
    else if (pressure == 1) {
        result = 0x26b1;
    }
    else if (pressure == 2) {
        result = 0x26b2;
    }
    else {
        result = 0x26b0;
    }
    return result;
}
